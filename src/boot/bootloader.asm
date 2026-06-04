;
; Created by ich on 03 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00              ; tell assembler where to start
bits 16                 ; 16-bit 'real' mode

;
; FAT12 Header
;

jmp short start            ; jump to start
nop                        ; no operation

;
; ---- BIOS Parameter Block (bpb) ----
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
bpb_mgh:    dw  2           ; magnetic head count
bpb_hsc:    dd  0           ; hidden sector count
bpb_lsc:    dd  0           ; large sector count

; ---- Extended Boot Record (ebr) ----
ebr_ddn:    db  0               ; disk drive number, 0x00 = floppy, 0x80 = HDD
ebr_res:    db  0               ; reserved
ebr_ebs:    db  29h             ; extended boot signature
ebr_vsn:    dd  1161            ; volume serial number | volume ID, 4 bytes
ebr_fvl:    db  'DISK       '   ; file volume label, 11 bytes
ebr_fst:    db  'FAT12   '      ; filesystem type, 8 bytes


; disk routines
; LBA adr -> CHS adr
; params:
;   - cx [bits 0-5]     -> sector number
;   - cx [bits 6-15]    -> cylinder
;   - dh -> heads


lba_to_chs:

    push ax
    push dx

    xor dx, dx          ; dx = 0
    div word [bpb_spt]  ; ax = LBA % SPT
                        ; dx = LBA % SPT

    inc dx              ; dx = LBA % SPT + 1 = sector
    mov cx, dx          ; cx = sector

    xor dx, dx          ; dx = 0
    div word [bpb_mgh]  ; ax = (LBA / SPT) / Heads
                        ; dx = (LBA / SPT) % Heads = head

    mov dh, dl          ; dh = head
    mov ch, al          ; ch = cylinder (lower 8 bits)
    shl ah, 6
    or cl, ah           ; put upper 2 bits of cylinder in cl

    pop ax
    mov dl, al          ; restore dl
    pop ax
    ret

; 17:46



start:
    jmp main

; db = Define Byte,
; 0x0D = \r -> return to line beginning
; 0x0A = \n -> open new line
; 0x00 = \0 -> NULL terminator
msg_hw: db 0x0A, 'Hello, World! Welcome to ASOS, V 0.1', 0x0D, 0x0A, 0x00
msg_cb: db 'Created by Thomas Ofner on 03 June, 2026', 0x0D, 0x0A, 0x00

rt_chev_03: db 0x0A, '>>> ', 0x00      ; 3 right chevrons for CLI interface, AKA 'prompt'

; print to screen, 1:1 to puts() func in C
puts:
    push si             ; push si address onto stack
    push ax             ; push ax onto stack

.loop:
    lodsb               ; loads next char into al [Load String Byte]
    or al, al           ; verify if al is null
    jz .done            ; goto .done if NULL

    mov ah, 0x0e        ; prepare bios interrupt for TTY
    mov bh, 0           ; set page number to 0
    int 0x10            ; bios interrupt -> video mode

    jmp .loop           ; loop while al is not NULL

.done:
    pop ax              ; restore ax
    pop si              ; restore si
    ret                 ; return
; end of print


main:

    ; set up registers
    mov ax, 0
    mov ds, ax          ; Zeroize Data Segment register
    mov es, ax          ; Zeroize Extra Segment register
    mov ss, ax          ; Zeroize Segment Stack register
    mov sp, 0x7C00      ; Set Stack Pointer register to program address

    ; print messages
    mov si, msg_hw      ; move address of msg_hw into si
    call puts           ; call puts and print msg

    mov si, msg_cb      ; move address of msg_cb into si
    call puts           ; call puts and print msg

    mov si, rt_chev_03  ; look 2 lines up :)
    call puts

    jmp .halt           ; end program

.halt:
    hlt                 ; CPU halt
    jmp .halt           ; loop


times 510-($-$$) db 0   ; fill empty space up with 0
dw 0AA55h               ; mark as boot sector
