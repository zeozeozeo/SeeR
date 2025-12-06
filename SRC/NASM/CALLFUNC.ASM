; version SeeR callasm.c for Nasm
; Red Plait (redplait@usa.net)
;
; Notes:
; * bad idea to use ebx register coz it used in PIC code - at least we need
;   save it and restore before return
; * leave will correct our stack (if it will not changed in called functions :-)

[BITS 32]
[GLOBAL _callfunc]
[GLOBAL _callmember]
[GLOBAL _callfunc_d]
[GLOBAL _callmember_d]

[SECTION .text]
; prototype: int callfunc(void *func, void *params, int count)
_callfunc:
        mov ecx, [esp+0xC]      ; count
        or ecx, ecx
        jnz short .l_30
        mov eax, [esp+4]        ; func
        jmp eax                 ; ret will be in called function
.l_30:
        push edi
        push esi
        mov edi, [esp+4+8]      ; func
        mov esi, [esp+8+8]      ; params
        push ebp                ; standard stack frame
        mov ebp, esp
        sub esp, ecx
        mov edx, ecx
        shr ecx, 2
        jcxz .endl1
.loop1:
        mov eax, [esi]
        mov [esp], eax
        add esp, 4
        add esi, 4
        loop .loop1
        sub esp, edx
.endl1:
        call edi
        leave           ; yep, leave will correct stack coz above I created
                        ; standard stack frame. I hope all called function
                        ; will not change ebp :-)
        pop esi
        pop edi
        ret

; prototype: int callmember(void *func, void *params, int count)
_callmember:
        jmp short _callfunc

; prototype: double callfunc_d(void *func, void *params, int count)
_callfunc_d:
        jmp short _callfunc

; prototype: double callmember_d(void *func, void *params, int count)
_callmember_d:
        jmp short _callfunc
