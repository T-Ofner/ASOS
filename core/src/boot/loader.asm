;
; Created by ich on 08 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7E00
bits 16

db 'ST02'

; BIOS Parameter Block references from BOOT.BIN
bpb_spt:    equ 0x7C18          ; sectors per track
bpb_mhc:    equ 0x7C1A          ; magnetic head count

; Extended Boot Record references from BOOT.BIN
ebr_bdn:    equ 0x7C24          ; BIOS drive number: 0x00 = floppy, 0x80 = HDD

main:

    cli

    xor ax, ax

    mov ds, ax

    mov ax, 0x9000
    mov ss, ax
    mov sp, 0xFFFF

    sti
    cld

    mov si, loadermsg
    call puts

    mov ax, 0x1000
    mov es, ax
    xor bx, bx

    mov ax, 40
    mov cx, 1
    call read

    jmp 0x1000:0x0004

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

read:

    push cx
    call lba_to_chs
    pop ax

    mov ah, 2
    mov di, 3

    .retry:

        pusha

        mov dl, [ebr_bdn]
        stc
        int 13h
        jnc .done

        popa
        call diskReset

        dec di
        jnz .retry

    .readFail:
        jmp diskError

    .done:

        popa
        ret

diskReset:

    pusha
    mov ah, 0
    mov dl, [ebr_bdn]
    stc
    int 13h
    jc .fail

    popa

    ret

    .fail:

        popa
        jmp diskError

lba_to_chs:

    push ax

    xor dx, dx
    div word [bpb_spt]
    inc dx
    mov cl, dl

    xor dx, dx
    div word [bpb_mhc]

    mov dh, dl
    mov ch, al
    shl ah, 6
    or cl, ah

    mov dl, [ebr_bdn]
    pop ax
    ret

halt:

    cli
    hlt
    jmp halt

pressToReboot:

    mov si, msg_pressToReboot
    call puts

    mov ah, 0
    int 16h

    jmp 0xFFFF:0x0000

diskError:

    mov si, err_diskError
    call puts

    jmp pressToReboot

loadermsg:          db '[LOADER.BIN]  -> INITIALIZING LOADER.BIN', 0x0D, 0x0A, 0x00
msg_pressToReboot:  db 0x0A, 0x0A, 'Press any key to reboot.', 0x0D, 0x0A, 0x00

err_diskError:      db '[LOADER.BIN]  -> ERROR: 0x0001h DISK ERROR', 0x0D, 0x0A, 0x00
err_kernelNotFound: db '[LOADER.BIN]  -> ERROR: 0x0002h KERNEL.BIN NOT FOUND', 0x0D, 0x0A, 0x00
