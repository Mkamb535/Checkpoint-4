/*
 * File:        ikdb.c
 * Course:      COMP 2659 - Computing Machinery II
 * Instructor:  Steve Kalmar
 * Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo
 *
 * Purpose:     Implements the custom keyboard and mouse driver
 *              including interrupt handling and buffered keyboard input.
 */

#include <osbind.h>
#include "ikbd.h"
#include "isr.h"

/* Hardware register addresses. */

#define IKBD_STATUS_ADDR 0xFFFC00UL
#define IKBD_DATA_ADDR   0xFFFC02UL
#define MIDI_CTRL_ADDR   0xFFFC04UL
#define MFP_IMRB_ADDR    0xFFFA15UL

/* ACIA status bits. */

#define ACIA_RX_FULL 0x01
#define ACIA_IRQ     0x80
#define ACIA_ERROR   0x70

/* MFP keyboard interrupt bit. */

#define IKBD_MASK 0x40

/* Standard MIDI ACIA control settings. */

#define MIDI_DISABLED 0x15
#define MIDI_ENABLED  0x95

/* Mouse packet states. */

#define WAIT_HEADER 0
#define WAIT_X      1
#define WAIT_Y      2

#define MOUSE_HEADER_MASK 0xFC
#define MOUSE_HEADER      0xF8

#define SCREEN_MAX_X 639
#define SCREEN_MAX_Y 399

static volatile UINT8 *ikbd_status =
    (volatile UINT8 *)IKBD_STATUS_ADDR;

static volatile UINT8 *ikbd_data =
    (volatile UINT8 *)IKBD_DATA_ADDR;

static volatile UINT8 *midi_control =
    (volatile UINT8 *)MIDI_CTRL_ADDR;

static volatile UINT8 *mfp_imrb =
    (volatile UINT8 *)MFP_IMRB_ADDR;

/* Original interrupt vector. */

static Vector original_ikbd;
static BOOL installed = FALSE;

/* Circular keyboard buffer. */

static volatile UINT8 key_buffer[KEY_BUFFER_SIZE];

static volatile UINT16 head = 0;
static volatile UINT16 tail = 0;

/* Current state of every keyboard key. */

static volatile UINT8 key_state[128];

/* Mouse state. */

static volatile int mouse_x = 320;
static volatile int mouse_y = 200;

static volatile UINT8 mouse_buttons = 0;

static UINT8 packet_state = WAIT_HEADER;
static UINT8 packet_buttons = 0;
static int delta_x = 0;

/*
 * Function:      mask_ikbd
 * Purpose:       Temporarily masks IKBD interrupts.
 * Precondition:  Supervisor mode.
 * Returns:       UINT8 - Previous MFP interrupt mask.
 */
static UINT8 mask_ikbd(void)
{
    UINT8 old_mask;

    old_mask = *mfp_imrb;

    *mfp_imrb = old_mask & (UINT8)~IKBD_MASK;

    return old_mask;
}

/*
 * Function:      restore_ikbd_mask
 * Purpose:       Restores the previous IKBD mask bit.
 * Inputs:        UINT8 old_mask - original IKBD interrupt
 *                                 mask setting
 * Precondition:  Supervisor mode.
 */
static void restore_ikbd_mask(UINT8 old_mask)
{
    UINT8 current;

    current = *mfp_imrb;

    current &= (UINT8)~IKBD_MASK;
    current |= old_mask & IKBD_MASK;

    *mfp_imrb = current;
}

/*
 * Function: reset_input_state
 * Purpose:  Initializes keyboard and mouse state.
 * Inputs:   Void
 * Outputs:  Void
 */
static void reset_input_state(void)
{
    int i;

    head = 0;
    tail = 0;

    for (i = 0; i < 128; i++)
        key_state[i] = 0;

    mouse_x = 320;
    mouse_y = 200;
    mouse_buttons = 0;

    packet_state = WAIT_HEADER;
    packet_buttons = 0;
    delta_x = 0;
}

/*
 * Function:     install_ikdb
 * Purpose:      Installs the custom IKBD ISR.
 * Precondition: Called from user mode.
 */
void install_ikbd(void)
{
    long old_ssp;
    UINT8 old_mask;

    if (installed)
        return;

    reset_input_state();

    old_ssp = Super(0L);

    old_mask = mask_ikbd();

    *midi_control = MIDI_DISABLED;

    Super(old_ssp);

    original_ikbd = install_vector(IKBD_VECTOR,
                                   ikbd_isr);

    old_ssp = Super(0L);

    restore_ikbd_mask(old_mask);

    Super(old_ssp);

    installed = TRUE;
}

/*
 * Function:     uninstall_ikbd
 * Purpose:      Restores the original TOS IKBD ISR.
 * Precondition: Called from user mode.
 */
void uninstall_ikbd(void)
{
    long old_ssp;
    UINT8 old_mask;

    if (!installed)
        return;

    old_ssp = Super(0L);

    old_mask = mask_ikbd();

    Super(old_ssp);

    install_vector(IKBD_VECTOR, original_ikbd);

    old_ssp = Super(0L);

    *midi_control = MIDI_ENABLED;

    restore_ikbd_mask(old_mask);

    Super(old_ssp);

    installed = FALSE;
}

/*
 * Function: enqueue_key
 * Purpose:  Adds a key press to the circular queue.
 * Inputs:   UINT8 scancode - the 8 bit keyboard 
 *                            scancode to store
 * Notes:    Discards new input if the queue is full.
 */
static void enqueue_key(UINT8 scancode)
{
    UINT16 next;

    next = (head + 1) & (KEY_BUFFER_SIZE - 1);

    if (next != tail) {
        key_buffer[head] = scancode;
        head = next;
    }
}

/*
 * Function: process_key
 * Purpose:  Processes keyboard make and break codes.
 * Inputs:   UINT8 code - 8 bit make or break code
 */
static void process_key(UINT8 code)
{
    UINT8 scancode;

    scancode = code & 0x7F;

    if (code & 0x80) {
        key_state[scancode] = 0;
    }
    else {
        if (!key_state[scancode])
            enqueue_key(scancode);

        key_state[scancode] = 1;
    }
}

/*
 * Function: signed_delta
 * Purpose:  Converts an unsigned byte into a
 *           signed mouse movement value.
 * Inputs:   UINT8 value - represents mouse movement
 * Outputs:  int - signed mouse movement value
 */
static int signed_delta(UINT8 value)
{
    if (value & 0x80)
        return (int)value - 256;

    return (int)value;
}

/*
 * Function: clamp_coordinate
 * Purpose:  Keeps a coordinate within its bounds.
 * Inputs:   int value
 */
static int clamp_coordinate(int value, int maximum)
{
    if (value < 0)
        return 0;

    if (value > maximum)
        return maximum;

    return value;
}

/*
 * Function: update_mouse
 * Purpose:  Applies a completed mouse packet.
 * Inputs:   int dx - horizontal displacement of mouse
 *           int dy - vertical displacement of mouse
 */
static void update_mouse(int dx, int dy)
{
    mouse_x = clamp_coordinate(mouse_x + dx,
                               SCREEN_MAX_X);

    mouse_y = clamp_coordinate(mouse_y + dy,
                               SCREEN_MAX_Y);

    mouse_buttons = packet_buttons;
}

/*
 * Function: process_byte
 * Purpose:  Processes one byte of keyboard or
 *           mouse input using a finite state machine.
 * Inputs:   UINT8 value - byte recieved from IKBD
 */
static void process_byte(UINT8 value)
{
    switch (packet_state) {

        case WAIT_HEADER:

            if ((value & MOUSE_HEADER_MASK)
                == MOUSE_HEADER) {

                packet_buttons = value & 0x03;
                packet_state = WAIT_X;
            }
            else {
                process_key(value);
            }

            break;

        case WAIT_X:

            delta_x = signed_delta(value);
            packet_state = WAIT_Y;
            break;

        case WAIT_Y:

            update_mouse(delta_x,
                         signed_delta(value));

            packet_state = WAIT_HEADER;
            break;
    }
}

/*
 * Function: do_IKBD_ISR
 * Purpose:  Services an incoming IKBD interrupt.
 * Notes:    Called from assembly in supervisor mode.
 */
void do_IKBD_ISR(void)
{
    UINT8 status;
    UINT8 value;

    status = *ikbd_status;

    if (!(status & ACIA_IRQ))
        return;

    if (status & (ACIA_RX_FULL | ACIA_ERROR)) {

        value = *ikbd_data;

        if (status & ACIA_ERROR) {
            packet_state = WAIT_HEADER;
            return;
        }

        process_byte(value);
    }
}

/*
 * Function: keyboard_pending
 * Purpose:  Checks whether keyboard input is queued.
 * Outputs:  BOOL -> TRUE - an input is waiting to be processed
 *                -> FALSE - the keyboard queue is empty
 */
BOOL keyboard_pending(void)
{
    return head != tail;
}

/*
 * Function: read_scancode
 * Purpose:  Removes the oldest queued key press.
 * Returns:  UINT8 - Scancode, or zero if the queue is empty.
 */
UINT8 read_scancode(void)
{
    long old_ssp;
    UINT8 old_mask;
    UINT8 value = 0;

    old_ssp = Super(0L);

    old_mask = mask_ikbd();

    if (head != tail) {

        value = key_buffer[tail];

        tail = (tail + 1) &
               (KEY_BUFFER_SIZE - 1);
    }

    restore_ikbd_mask(old_mask);

    Super(old_ssp);

    return value;
}

/*
 * Function: key_is_down
 * Purpose:  Checks whether a key is held down.
 * Inputs:   UINT8 scancode - the scancode that 
 *                            is being checked
 * Outputs:  BOOL -> TRUE - the key is currently pressed down
 *                -> FALSE - the key is not pressed down
 */
BOOL key_is_down(UINT8 scancode)
{
    if (scancode >= 128)
        return FALSE;

    return key_state[scancode] != 0;
}

/*
 * Function: get_mouse_state
 * Purpose:  Copies a consistent snapshot of the
 *           current mouse position and buttons.
 * Inputs:   MouseState *mouse - current mouse state
 */
void get_mouse_state(MouseState *mouse)
{
    long old_ssp;
    UINT8 old_mask;

    old_ssp = Super(0L);

    old_mask = mask_ikbd();

    mouse->x = mouse_x;
    mouse->y = mouse_y;
    mouse->buttons = mouse_buttons;

    restore_ikbd_mask(old_mask);

    Super(old_ssp);
}
