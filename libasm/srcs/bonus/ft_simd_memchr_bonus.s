BITS 64

section .text
global ft_simd_memchr

;;;;;;;;;;;;;;;;;
; void *ft_simd_memchr(const void *s, int c, size_t n);
ft_simd_memchr:
	push rcx
	push rsi
	push rdi
	;; Stack size 24

;	mov rdx, rdi

	;loop:
	;	xorps xmm1, xmm1		; xmm1 = 0
	;	movdqu xmm1, rdx		; Moving the first 16 bytes of our string on xmm1
	;	pcmpeqb xmm1, rsi		; Compare every lane of our xmm1 register to check if a lane contain the wanted character
	;	pmovmskb rbx, xmm1		;
	;	test rbx, rbx
	;	jnz ft_simd_memchr_end	; If we have find the character
;
;		add rdx, 16				; Skip those 16 bytes of the string
;		jmp loop
;
;	memchr_not_found:
;		xor rax, rax
;	ft_simd_memchr_end:
;		pop rdi
;		pop rsi
;		pop rcx
;		;; Stack size 0
;		ret
