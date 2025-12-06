; version FIXED.H on Nasm
; Red Plait (redplait@usa.net)
; Notes:
; * bad idea use absolutely address to errno - what if someone will want
;   to make shared library from SeeR ? Much better to pass address onto
;   errno
; Also see notes in callasm.asm file

[BITS 32]
[GLOBAL ___fixedmul]
[GLOBAL ___fixeddiv]
;[EXTERN errno]

[SECTION .text]
; prototype: int __fixedmul(int x, int y, int *errno)
___fixedmul:
        push ebx
        mov ecx, [esp+4+4]      ; x
        mov ebx, [esp+8+4]      ; y
        mov eax, ecx
        imul ebx
        shrd eax, edx, 0x10
        shr edx, 0x10
        jz .l_3E
        cmp dx, 0xFFFF
        jz .l_3E
        mov eax, [esp+0xC+4]    ; errno address
        or eax, eax
        jz .skip_errno
        mov dword [eax], 2      ; *errno = 2
.skip_errno:
        mov eax, 0x7FFFFFFF
        cmp ecx, 0
        jge .l_37
        neg eax
.l_37:
        cmp ebx, 0
        jge .l_3E
        neg eax
.l_3E:
        pop ebx
        ret     ; stack will cleared by calling function

; prototype: int __fixeddiv(int x, int y, int *errno)
___fixeddiv:
        mov eax, [esp+4]        ; x
        mov ecx, [esp+8]        ; y
        push ebx
        xor ebx, ebx
        or eax, eax
        jns .l_6C
        neg eax
        inc ebx
.l_6C:
        or ecx, ecx
        jns .l_73
        neg ecx
        inc ebx
.l_73:
        mov edx, eax
        shr edx, 0x10
        shl eax, 0x10
        cmp edx, ecx
        jnb .l_85
        div ecx
        or eax, eax
        jns .l_94
.l_85:
        mov eax, [esp+0xC+4]    ; errno address
        or eax, eax
        jz .skip_errno
        mov dword [eax], 2      ; *errno = 2
.skip_errno:
        mov eax, 0x7fffffff
.l_94:
        test ebx, 1
        jz .l_9E
        neg eax
.l_9E:
        pop ebx
        ret
