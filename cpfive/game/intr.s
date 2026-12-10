; File:        intr.s
; Course:      COMP 2659 - Computing Machinery II
; Instructor:  Steve Kalmar
; Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo 

; Interrupt masking utilities.
; Both routines require supervisor mode.

        xdef    _disable_interrupts
        xdef    _restore_interrupts
        xdef    _in_supervisor_mode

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

; Returns 1 if the CPU is in supervisor mode.
; Returns 0 if the CPU is in user mode.

_in_supervisor_mode:
        moveq   #0,d0
        move.w  sr,d0
        andi.w  #$2000,d0
        sne     d0
        andi.l  #1,d0
        rts
