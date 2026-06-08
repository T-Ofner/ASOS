;
; Created by ich on 06 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00
bits 16

jmp short boot
nop

; BIOS Parameter Block
bpb_oem:    db  'ASOS A01'      ; OEM identifier, 8 bytes
bpb_bps:    dw  512             ; bytes per sector
bpb_spc:    db  1               ; sectors per cluster
bpb_rsc:    dw  1               ; reserved sector count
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
ebr_dvl:    db  'DISK0      '   ; disk volume label, 11 bytes
ebr_fst:    db  'FAT12   '      ; filesystem type, 8 bytes

boot:

    cli

    mov ax, 0

    mov ds, ax
    mov es, ax

    mov ss, ax
    mov sp, 0x7C00

    sti

    mov si, bootmsg
    call puts

    mov [ebr_bdn], dl

    mov ax, 33
    mov cx, 1
    mov bx, 0x7E00
    call disk_read

    cmp byte [0x7E00], 'S'
    jne stage2_error
    cmp byte [0x7E01], 'T'
    jne stage2_error
    cmp byte [0x7E02], '2'
    jne stage2_error

    ;mov si, msg_st2Pass
    ;call puts

    jmp 0x0000:0x7E03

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

; disk routines
; ax: LBA address
; cl: n of sectors to read (0 < n < 129 = 128 sectors max)
; dl: drive number
; es:bx: mem address where to store read data
disk_read:

    push ax
    push bx
    push cx
    push dx
    push di

    push cx
    call lba_chs
    pop ax

    mov ah, 0x2
    mov di, 0x3

    .retry:

        pusha

        mov dl, [ebr_bdn]
        stc
        int 13h
        jnc .done

        popa
        call disk_reset

        dec di
        test di, di
        jnz .retry

    .read_fail:
        jmp readErr


    .done:

        popa

        pop di
        pop dx
        pop cx
        pop bx
        pop ax

        ret

disk_reset:

    pusha

    mov ah, 0x0
    mov dl, [ebr_bdn]
    stc
    int 13h
    jc .fail

    popa

    ret

    .fail:
        popa
        jmp readErr


lba_chs:

    push ax
    push bx

    xor dx, dx
    div word [bpb_spt]      ; dx:ax (0000:LBA_ADR) / Sectors Per Track (18) = dx
    inc dx
    mov cl, dl

    xor dx, dx
    div word [bpb_mhc]      ; ax = (LBA_ADR / SPT) / MHC -> cylinder; dx = (LBA / SPT) % MHC -> head

    mov dh, dl              ; dl = head, BIOS expects it in dh
    mov ch, al              ; al = cylinders according to BIOS
    shl ah, 6
    or cl, ah               ; merge cl and al

    mov dl, [ebr_bdn]

    pop bx
    pop ax

    ret

press_to_reboot:

    mov si, msg_reboot
    call puts

    mov ah, 0
    int 16h
    jmp 0xFFFF:0x0000

readErr:

    mov si, err_read
    call puts
    jmp press_to_reboot

stage2_error:

    mov si, err_st2Inval
    call puts
    jmp press_to_reboot


bootmsg:            db 0x0A, 'Hello, World! Welcome to ASOS A01!', 0x0D, 0x0A, 'Copyright (c) 2026, Thomas C. Ofner', 0x0D, 0x0A, 0x0D, 0x0A, 0x00

msg_reboot:         db 0x0A, 0x0A, 'Press any key to reboot.', 0x0D, 0x0A, 0x00

;msg_st2Pass:        db 0x0A, '[BOOT.BIN] -> SUCCESS:        STAGE 2 SIGNATURE: PASS', 0x0D, 0x0A, 0x00

err_st2Inval:       db 0x0A, '[BOOT.BIN] -> ERROR:          STAGE 2 SIGNATURE: FAIL', 0x0D, 0x0A, 0x00

err_read:           db 0x0A, '[BOOT.BIN] -> ERROR:          DISK READ FAILED', 0x0D, 0x0A, 0x00


times 510-($-$$) db 0
dw 0AA55h