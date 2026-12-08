; COMP 2659 - Checkpoint 5
; Interrupt masking utilities.
; Both routines require supervisor mode.

        xdef    _disable_interrupts
        xdef    _restore_interrupts

; Saves the current status register in D0.
; Sets interrupt priority mask to level 7.

_disable_interrupts:
        moveq   #0,d0
        move.w  sr,d0
        ori.w   #$0700,sr
        rts

; Restores the previously saved status register.

_restore_interrupts:
        move.w  4(sp),sr
        rts
