;
; Created by ich on 06 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00
bits 16

main:

     cli

     mov ax, 0x0000

     mov ds, ax
     mov es, ax

     mov ss, ax
     mov sp, 0x7C00

     sti

;
;==================================================
;

     mov si, msg_hw
     call puts

     mov si, msg_lk
     call puts

;
;==================================================
;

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

msg_hw: db 0x0A, 'Hello, World! Welcome to ASOS v0.1!', 0x0D, 0x0A, 'Created by Thomas C. Ofner on 04 June 2026.', 0x0D, 0x0A, 0x0A, 0x00
msg_lk: db '[boot.bin] -> LOADING KERNEL...', 0x0D, 0x0A, 0x00

times 510-($-$$) db 0
dw 0AA55h
