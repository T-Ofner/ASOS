;
; Created by ich on 3 June 2026
;
; Copyright (c) 2026 Thomas C. Ofner
;

org 0x7C00              ; tell assembler where to start
bits 16                 ; 16-bit real mode

; jump to main
start:
    jmp main

; db = Define Byte,
; 0x0D = \r -> return to line beginning+
; 0x0A = \n -> open new line
; 0x00 = \0 -> NULL terminator
msg_hw: db 'Hello, World!', 0x0D, 0x0A, 0x00
msg_cb: db 'Created by Thomas Ofner on 3 June 2026', 0x0D, 0x0A, 0x00

; print to screen
puts:
    push si             ; push si address onto stack
    push ax             ; push ax onto stack

.loop:
    lodsb               ; loads next char in al [Load String Byte]
    or al, al           ; verify if next char is null
    jz .done            ; if al = NULL, goto .done

    mov ah, 0x0e        ; set up bios interrupt for TTY
    mov bh, 0           ; set page number to 0
    int 0x10            ; bios interrupt

    jmp .loop

.done:
    pop ax              ; clear ax
    pop si              ; clear si
    ret                 ; return

; main entry
main:

    ; set the data segment and extra segment to 0
    mov ax, 0
    mov ds, ax
    mov es, ax

    ; set the segment stack to 0 and set the stack pointer to the top
    mov ss, ax
    mov sp, 0x7C00

    ; print message
    mov si, msg_hw      ; into si, move the address of msg_hw
    call puts           ; call puts and print msg

    mov si, msg_cb       ; into si, move the address if  msg_cb
    call puts           ; call puts and print msg

    jmp .halt           ; end

.halt:
    hlt                 ; CPU halt
    jmp .halt           ; loop


times 510-($-$$) db 0   ; fill empty space up with NULL
dw 0AA55h               ; mark as boot sector
