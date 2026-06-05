;
; Created by ich on 03 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00
bits 16

; ============================================================
; FAT12 header
; ============================================================

jmp start
nop

; ============================================================
; BIOS Parameter Block
; ============================================================

bpb_oem:    db  'ASOSv0.1'  ; OEM identifier, 8 bytes
bpb_bps:    dw  512         ; bytes per sector
bpb_spc:    db  1           ; sectors per cluster
bpb_rsc:    dw  1           ; reserved sector count
bpb_fsc:    db  2           ; FAT sector count
bpb_dec:    dw  0E0h        ; (root) directory entry count
bpb_tsc:    dw  2880        ; total sector count
bpb_mdt:    db  0F0h        ; media descriptor type
bpb_spf:    dw  9           ; sectors per FAT
bpb_spt:    dw  18          ; sectors per track
bpb_mhc:    dw  2           ; magnetic head count
bpb_hsc:    dd  0           ; hidden sector count
bpb_lsc:    dd  0           ; large sector count

; ============================================================
; Extended Boot Record
; ============================================================

ebr_bdn:    db  0               ; BIOS drive number: 0x00 = floppy, 0x80 = HDD
ebr_res:    db  0               ; reserved
ebr_ebs:    db  29h             ; extended boot signature
ebr_vsn:    dd  1161            ; volume serial number
ebr_dvl:    db  'DISK0      '   ; disk volume label, 11 bytes
ebr_fst:    db  'FAT12   '      ; filesystem type, 8 bytes

start:
    jmp main

; ============================================================
; Data
; ============================================================

msg_hw:     db  0x0A, 'Hello, World! Welcome to ASOS, V 0.1', 0x0D, 0x0A, 0x00
msg_cb:     db  'Created by Thomas Ofner on 03 June, 2026', 0x0D, 0x0A, 0x00
rt_chev_03: db  0x0A, '>>> ', 0x00

; ============================================================
; Error data
; ============================================================


; TODO: Error data

; ============================================================
; Main
; ============================================================

main:
    mov ax, 0
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    mov si, msg_hw
    call puts

    mov si, msg_cb
    call puts

    mov si, rt_chev_03
    call puts

    jmp .halt

.halt:
    cli
    hlt
    jmp .halt

; ============================================================
; Display routine
; ============================================================

; puts
; params:
;   - si: address of zero-terminated string
puts:
    push si
    push ax

.loop:
    lodsb           ; Load String Byte (next char)
    or al, al
    jz .done

    mov ah, 0x0E    ; TTY
    mov bh, 0       ; page number
    int 0x10        ; video mode

    jmp .loop

.done:
    pop ax
    pop si
    ret

; ============================================================
; Disk routines
; ============================================================

; lba_to_chs
; params:
;   - ax: LBA sector number
;   - dl: BIOS drive number
; returns:
;   - ch: cylinder low 8 bits
;   - cl: bits 0-5 = sector number
;   - cl: bits 6-7 = cylinder high 2 bits
;   - dh: = head number
lba_to_chs:
    push ax
    push dx

    xor dx, dx
    div word [bpb_spt]

    inc dx
    mov cx, dx

    xor dx, dx
    div word [bpb_mhc]

    mov dh, dl
    mov ch, al
    shl ah, 6
    or cl, ah

    pop ax
    mov dl, al
    pop ax
    ret

times 510-($-$$) db 0
dw 0AA55h