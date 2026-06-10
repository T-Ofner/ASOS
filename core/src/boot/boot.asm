;
; Created by ich on 06 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00
bits 16

jmp short main
nop

; BIOS Parameter Block
bpb_oem:    db  'ASOS A01'      ; OEM identifier, 8 bytes
bpb_bps:    dw  512             ; bytes per sector
bpb_spc:    db  1               ; sectors per cluster
bpb_rsc:    dw  8              ; reserved sector count
bpb_fsc:    db  2               ; FAT sector count
bpb_dec:    dw  0E0h            ; (root) directory entry count
bpb_tsc:    dw  2880            ; total sector count
bpb_mdt:    db  0F0h            ; media descriptor type
bpb_spf:    dw  9               ; sectors per FAT
bpb_spt:    dw  18              ; sectors per track
bpb_mhc:    dw  2               ; magnetic head count
bpb_hsc:    dd  0               ; hidden sector count
bpb_lsc:    dd  0               ; large sector count

; Extended Boot Record
ebr_bdn:    db  0               ; BIOS drive number: 0x00 = floppy, 0x80 = HDD
ebr_res:    db  0               ; reserved
ebr_ebs:    db  29h             ; extended boot signature
ebr_vsn:    dd  0x1161          ; volume serial number
ebr_dvl:    db  'ASOS       '   ; disk volume label, 11 bytes
ebr_fst:    db  'FAT12   '      ; filesystem type, 8 bytes

db 'ST01'

main:

    cli

    xor ax, ax

    mov ds, ax
    mov es, ax

    mov ss, ax
    mov sp, 0x7C00

    sti
    cld

    mov [ebr_bdn], dl

    mov si, bootmsg
    call puts

    mov ax, 1
    mov cx, 1
    mov bx, 0x7E00
    call read

    cmp dword [0x7E00], 'ST02'
    jne st2_SigInval

    mov si, msg_st2_sig_PASS
    call puts

    jmp 0x0000:0x7E04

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

st2_SigInval:

    mov si, err_st2_SigInval
    call puts

    jmp pressToReboot

bootmsg:            db 0x0A, 'Hello, World! Welcome to ASOS A01!', 0x0D, 0x0A, 'Copyright (c) 2026, Thomas C. Ofner', 0x0D, 0x0A, 0x0D, 0x0A, 0x0D, 0x0A, 0x00
msg_pressToReboot:  db 0x0A, 0x0A, 'Press any key to reboot.', 0x0D, 0x0A, 0x00

msg_st2_sig_PASS:   db '[BOOT.BIN]    -> FOUND LOADER.BIN', 0x0D, 0x0A, 0x00
err_diskError:      db '[BOOT.BIN]    -> ERROR: 0x0001h DISK ERROR', 0x0D, 0x0A, 0x00
err_st2_SigInval:   db '[BOOT.BIN]    -> ERROR: 0x0002h STAGE 2 SIGNATURE INVALID', 0x0D, 0x0A, 0x00

times 510-($-$$) db 0
dw 0AA55h
