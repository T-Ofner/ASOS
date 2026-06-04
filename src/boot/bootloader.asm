;
; Created by ich on 03 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00
bits 16

;
; ============================================================================
; FAT12 Boot Sector Header
; ============================================================================
;

jmp start

;
; ----------------------------------------------------------------------------
; BIOS Parameter Block (BPB)
; ----------------------------------------------------------------------------
;

bpb_oem:    db  'ASOSv0.1'  ; OEM ID, 8 bytes
bpb_bps:    dw  512         ; bytes per sector
bpb_spc:    db  1           ; sectors per cluster
bpb_rsc:    dw  1           ; reserved sector count
bpb_fco:    db  2           ; FAT count
bpb_dec:    dw  0E0h        ; directory entries count
bpb_tsc:    dw  2880        ; total sector count
bpb_mdt:    db  0F0h        ; media descriptor type
bpb_spf:    dw  9           ; sectors per FAT
bpb_spt:    dw  18          ; sectors per track
bpb_mhc:    dw  2           ; magnetic head count
bpb_hsc:    dd  0           ; hidden sector count
bpb_lsc:    dd  0           ; large sector count

;
; ----------------------------------------------------------------------------
; Extended Boot Record (EBR)
; ----------------------------------------------------------------------------
;

ebr_ddn:    db  0               ; disk drive number, 0x00 = floppy, 0x80 = HDD
ebr_res:    db  0               ; reserved
ebr_ebs:    db  29h             ; extended boot signature
ebr_vsn:    dd  1161            ; volume serial number | volume ID, 4 bytes
ebr_fvl:    db  'DISK0      '   ; file volume label, 11 bytes
ebr_fst:    db  'FAT12   '      ; filesystem type, 8 bytes

;
; ============================================================================
; Disk Routines
; ============================================================================
;

;
; ----------------------------------------------------------------------------
; Convert LBA Address to CHS Address
; ----------------------------------------------------------------------------
;
; Params:
;   - ax: LBA address
;   - dl: drive number
;
; Returns:
;   - cx: [bits 0-5]     -> sector number
;   - cx: [bits 6-15]    -> cylinder
;   - dh: head number
;   - dl: drive number
;

lba_to_chs:

    push ax
    push dx

    xor dx, dx          ; dx = 0
    div word [bpb_spt]  ; ax = LBA / SPT
                        ; dx = LBA % SPT

    inc dx              ; dx = LBA % SPT + 1 = sector
    mov cx, dx          ; cx = sector

    xor dx, dx          ; dx = 0
    div word [bpb_mhc]  ; ax = (LBA / SPT) / Heads
                        ; dx = (LBA / SPT) % Heads = head

    mov dh, dl          ; dh = head
    mov ch, al          ; ch = cylinder lower 8 bits
    shl ah, 6
    or cl, ah           ; put upper 2 bits of cylinder in cl

    pop ax
    mov dl, al          ; restore dl
    pop ax
    ret

;
; ----------------------------------------------------------------------------
; Read Sectors from Disk
; ----------------------------------------------------------------------------
;
; Params:
;   - ax: LBA address
;   - al: n of sectors to read
;   - dl: drive number
;   - es:bx: mem address where to store read data
;

disk_read:

    push ax
    push bx
    push cx
    push dx
    push di

    push cx             ; save cl = number of sectors to read
    call lba_to_chs
    pop ax              ; al = number of sectors to read

    mov ah, 02h
    mov di, 10

.retry:
    pusha
    stc
    int 13h
    jnc .done

    popa
    call disk_reset

    dec di
    test di, di
    jnz .retry

.fail:
    jmp floppy_err

.done:
    popa

    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    ret

;
; ----------------------------------------------------------------------------
; Reset Disk Controller
; ----------------------------------------------------------------------------
;
; Params:
;   - dl: drive number
;

disk_reset:
    pusha
    mov ah, 0
    stc
    int 13h
    jc floppy_err
    popa
    ret

start:
    jmp main

;
; ============================================================================
; Data
; ============================================================================
;
; db = Define Byte
; 0x0D = \r -> return to line beginning
; 0x0A = \n -> open new line
; 0x00 = \0 -> NULL terminator
;

boot_drive: db 0

msg_hw: db 0x0A, 'Hello, World! Welcome to ASOS, V 0.1', 0x0D, 0x0A, 0x00
msg_cb: db 'Created by Thomas Ofner on 03 June, 2026', 0x0D, 0x0A, 0x00

msg_read: db 0x0A, 'Disk read result:', 0x0D, 0x0A, 0x00

rt_chev_03: db 0x0A, '>>> ', 0x00

;
; ----------------------------------------------------------------------------
; Error Messages
; ----------------------------------------------------------------------------
;

msg_kptrb: db 0x0A, 'Press any key to reboot.', 0x0D, 0x0A, 0x00

err_rf: db 0x0A,'READ FAILED.', 0x0D, 0x0A, 0x00
err_wf: db 0x0A,'WRITE FAILED.', 0x0D, 0x0A, 0x00

;
; ============================================================================
; Screen Output Routines
; ============================================================================
;
; Params:
;   - si: address of null-terminated string
;

puts:
    push si
    push ax

.loop:
    lodsb               ; loads next char into al [Load String Byte]
    or al, al
    jz .done

    mov ah, 0x0e        ; bios interrupt for TTY
    mov bh, 0           ; set page number to 0
    int 0x10            ; bios interrupt -> video mode

    jmp .loop

.done:
    pop ax
    pop si
    ret

;
; ----------------------------------------------------------------------------
; Print Fixed Number of Bytes
; ----------------------------------------------------------------------------
;
; Params:
;   - ds:si: address of data
;   - cx: number of bytes to print
;

print_bytes:
    push ax
    push bx
    push cx
    push si

.loop:
    lodsb

    cmp al, 0
    je .dot

    cmp al, 0x0D
    je .print

    cmp al, 0x0A
    je .print

    cmp al, 32
    jb .dot

    cmp al, 126
    ja .dot

.print:
    mov ah, 0x0E
    mov bh, 0
    int 0x10
    jmp .next

.dot:
    mov al, '.'
    mov ah, 0x0E
    mov bh, 0
    int 0x10

.next:
    loop .loop

.done:
    pop si
    pop cx
    pop bx
    pop ax
    ret

;
; ============================================================================
; Main
; ============================================================================
;

main:

    mov [boot_drive], dl

    ; setup segment and stack registers
    mov ax, 0
    mov ds, ax          ; Data Segment
    mov es, ax          ; Extra Segment
    mov ss, ax          ; zeroize Segment Stack
    mov sp, 0x7C00      ; Stack Pointer

    ; Hello, World!
    mov si, msg_hw
    call puts

    ; Created by ich
    mov si, msg_cb
    call puts

    jmp .halt

.halt:
    cli                 ; disable hw int
    hlt                 ; CPU halt
    jmp .halt           ; just in case

;
; ============================================================================
; Error Handlers
; ============================================================================
;

floppy_err:

    mov ax, 0
    mov ds, ax

    mov si, err_rf
    call puts

    mov si, msg_kptrb
    call puts

    jmp key_reboot

key_reboot:
    mov ah, 0
    int 16h             ; wait for key press
    jmp 0FFFFh:0        ; jump to BIOS start, reboot

times 510-($-$$) db 0   ; fill empty space up with 0
dw 0AA55h               ; mark as boot sector