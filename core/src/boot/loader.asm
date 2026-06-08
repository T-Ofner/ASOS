;
; Created by ich on 08 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7E00
bits 16

db 'ST2'

main:

    cli

    mov ax, 0

    mov ds, ax
    mov es, ax

    mov ss, ax
    mov sp, 0x7E03

    sti

    mov si, msg_st2Init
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



msg_st2Init:        db '[LOADER.BIN] -> INITIALIZING STAGE 2: LOADER.BIN', 0x0D, 0x0A, 0x00

msg_findKernel:     db '[LOADER.BIN] -> LOOKING FOR:    KERNEL.BIN', 0x0D, 0x0A, 0x00
msg_foundKernel:    db '[LOADER.BIN] -> FOUND:          KERNEL.BIN', 0x0D, 0x0A, 0x00

err_kernelNotFound: db '[LOADER.BIN] -> ERROR:          FAILED TO FIND KERNEL.BIN', 0x0D, 0x0A, 0x00
err_kernelInit:     db '[LOADER.BIN] -> ERROR:          FAILED TO INIT KERNEL.BIN', 0x0D, 0x0A, 0x00