; File:        video.s
; Course:      COMP 2659 - Computing Machinery II
; Instructor:  Steve Kalmar
; Team/Author: Ranvir Gill, Nehaal Irtija, Manjot Kambo 

; Video base register access for Atari ST.

        xdef    _read_video_base
        xdef    _write_video_base

; Returns the framebuffer address in D0.

_read_video_base:
        moveq   #0,d0
        lea     $FF8201,a0
        movep.w 0(a0),d0
        lsl.l   #8,d0
        rts

; Accepts a 256-byte aligned framebuffer address.
; Updates the high and middle video base bytes.

_write_video_base:
        move.l  4(sp),d0
        lsr.l   #8,d0
        lea     $FF8201,a0
        movep.w d0,0(a0)
        rts
