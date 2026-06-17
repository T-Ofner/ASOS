;
; Created by ich on 17 Jun 2026.
;

bits 16

section _TEXT class CODE

global _x86_Video_CharTTY
global _x86_Keyboard_ReadKey

_x86_Video_CharTTY:

    push bp
    mov bp, sp

    push bx

    mov ah, 0Eh
    mov al, [bp + 4]
    mov bh, [bp + 6]

    int 10h

    pop bx

    mov sp, bp
    pop bp
    ret

_x86_Keyboard_ReadKey:

    mov ah, 00h
    int 16h
    ret
