; File:        vbl_isr.s
; Course:      COMP 2659 - Computing Machinery II
; Instructor:  Steve Kalmar
; Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo 

; Vertical blank interrupt service routine.

        xdef    _vbl_isr
        xref    _do_VBL_ISR

_vbl_isr:
        movem.l d0-d2/a0-a2,-(sp)

        jsr     _do_VBL_ISR

        movem.l (sp)+,d0-d2/a0-a2

        rte
