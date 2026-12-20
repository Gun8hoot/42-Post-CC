
BITS 64

global payload
payload:
	push rbp
	mov rbp, rsp

	mov rax, 0x01 ; write
	mov rdi, 1    ; stdout
	mov rsi, msg  ; The string to write
	mov rdx, msg.len   ; The length of the string to write
	syscall

	pop rbp
	ret

section .rodata
msg: db "Hello from payload\n", 0x00
msg.len: equ $-msg
