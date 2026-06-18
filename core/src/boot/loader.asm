;
; Created by ich on 08 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7E00
bits 16

db 'ST02'

bpb_spt:    equ 0x7C18          ; sectors per track
bpb_mhc:    equ 0x7C1A          ; magnetic head count
ebr_bdn:    equ 0x7C24          ; BIOS drive number: 0x00 = floppy, 0x80 = HDD

DIR_BUFFER:     equ 0x0500
ROOT_LBA:       equ 20          ; reserved sectors + FATs = 2 + 2 * 9
ROOT_SECTORS:   equ 14          ; 224 entries * 32 / 512
DATA_LBA:       equ 34          ; first data sector, cluster 2
KERNEL_SEG:     equ 0x1000

main:

    cli

    xor ax, ax
    mov ds, ax
    mov es, ax

    mov ax, 0x9000
    mov ss, ax
    mov sp, 0xFFFF

    sti
    cld

    mov si, loadermsg
    call puts

    mov ax, ROOT_LBA
    mov cx, ROOT_SECTORS
    mov bx, DIR_BUFFER
    call read

    call findKernel

    cmp word [kernelSize + 2], 0
    jne kernelError

    mov ax, [kernelSize]
    add ax, 511
    jc kernelError

    mov cl, 9
    shr ax, cl
    or ax, ax
    jz kernelError

    mov cx, ax

    mov ax, [kernelCluster]
    cmp ax, 2
    jb kernelError

    sub ax, 2
    add ax, DATA_LBA

    push ax

    mov ax, KERNEL_SEG
    mov es, ax
    xor bx, bx

    pop ax
    call read

    jmp KERNEL_SEG:0x0000

findKernel:

    mov di, DIR_BUFFER
    mov dx, 224

    .next:

        cmp byte [di], 0
        je kernelError

        cmp byte [di], 0xE5
        je .skip

        cmp byte [di + 11], 0x0F
        je .skip

        push di
        push dx

        mov si, kernelName
        mov cx, 11
        repe cmpsb

        pop dx
        pop di

        je .found

    .skip:

        add di, 32
        dec dx
        jnz .next

        jmp kernelError

    .found:

        mov ax, [di + 26]
        mov [kernelCluster], ax

        mov ax, [di + 28]
        mov [kernelSize], ax

        mov ax, [di + 30]
        mov [kernelSize + 2], ax

        ret

puts:

    .loop:

        lodsb
        or al, al
        jz .done

        mov ah, 0x0E
        mov bh, 0
        int 0x10

        jmp .loop

    .done:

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

kernelError:

    mov si, err_kernelError
    call puts

    jmp pressToReboot

kernelName:         db 'KERNEL  BIN'

kernelCluster:      dw 0
kernelSize:         dd 0

loadermsg:          db '[LOADER.BIN]  -> LOADING KERNEL.BIN', 0x0D, 0x0A, 0x00

msg_pressToReboot:  db 0x0A, 0x0A, 'Press any key to reboot.', 0x0D, 0x0A, 0x00
err_diskError:      db '[LOADER.BIN]  -> ERROR: DISK ERROR', 0x0D, 0x0A, 0x00
err_kernelError:    db '[LOADER.BIN]  -> ERROR: KERNEL.BIN: INVALID', 0x0D, 0x0A, 0x00
