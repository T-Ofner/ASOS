;
; Created by ich on 16 Jun 2026.
;

bits 16

segment _ENTRY class CODE

extern _cstart_
global _start

_start:

    cli

    push cs
    pop ds

    push cs
    pop es

    push cs
    pop ss

    mov sp, 0
    mov bp, sp

    sti

    xor dh, dh
    push dx

    call _cstart_

.halt:

    cli
    hlt
    jmp .halt
