;
; Created by ich on 16 Jun 2026.
;

bits 16

segment _TEXT public align=1 class=CODE use16

extern kmain_

global _start
global _cstart_

_start:
_cstart_:
    call kmain_

.hang:
    hlt
    jmp .hang
