;
; Created by ich on 17 Jun 2026
;

bits 16

section _TEXT class CODE

global _x86_Video_CharTTY
global _x86_Keyboard_ReadKey
global _x86_Disk_ReadSectors
global _x86_Reboot
global _x86_Lock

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

_x86_Disk_ReadSectors:

    push bp
    mov bp, sp

    push bx
    push cx
    push dx
    push si
    push di
    push es

    mov ax, [bp + 6]
    xor dx, dx
    mov bx, 18
    div bx
    inc dl
    mov cl, dl

    xor dx, dx
    mov bx, 2
    div bx
    mov dh, dl
    mov ch, al
    shl ah, 6
    or cl, ah

    push ds
    pop es

    mov bx, [bp + 10]
    mov ah, 02h
    mov al, [bp + 8]
    mov dl, [bp + 4]
    mov di, 3

.retry:

    pusha
    stc
    int 13h
    jnc .success

    popa

    pusha
    mov ah, 00h
    mov dl, [bp + 4]
    stc
    int 13h
    popa

    dec di
    jnz .retry

    xor ax, ax
    jmp .done

.success:

    popa
    mov ax, 1

.done:

    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx

    mov sp, bp
    pop bp
    ret

_x86_Reboot:

    cli
    jmp 0xFFFF:0x0000

_x86_Lock:

    cli
    hlt
    jmp _x86_Lock
