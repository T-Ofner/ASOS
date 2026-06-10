;
; Created by ich on 06 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x0000
bits 16

db "KERN"

main:

    cli

    mov ax, 0x1000

    mov ds, ax
    mov es, ax

    mov ss, ax
    mov sp, 0xFFFE

    sti
    cld


    mov si, msg_ki
    call puts



    jmp .halt

    .halt:
        cli
        hlt
        jmp .halt

puts:

    push si
    push ax
    push bx

    .loop:
        lodsb
        or al, al
        jz .done

        mov ah, 0x0E
        mov bh, 0
        int 0x10

        jmp .loop

    .done:
        pop bx
        pop ax
        pop si
        ret

msg_ki: db '[KERNEL.BIN]  -> INITIALIZING KERNEL.BIN', 0x0D, 0x0A, 0x00
