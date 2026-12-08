; COMP 2659 - Checkpoint 5
; Keyboard and mouse interrupt service routine.

        xdef    _ikbd_isr
        xref    _do_IKBD_ISR

_ikbd_isr:
        movem.l d0-d2/a0-a2,-(sp)

        jsr     _do_IKBD_ISR

        movem.l (sp)+,d0-d2/a0-a2

        bclr    #6,$FFFA11

        rte
