global memsetc
global memsetv
global memsetca
global memalign
global memswap

section .text

memsetc:
;memset_0
%ifdef WINDOWS
; argc = 2
; arg1 = buf RCX
; arg2 = size_ RDX
;rdi, rax

%if __BITS__ = 32
push edi
mov edi, [esp + 8]
mov ecx, [esp + 12]
xor eax, eax
cld
rep stosb
pop edi
mov eax, [esp + 4]

%elif __BITS__ = 64
; RCX 
mov r8, rcx
mov r9, rdi
mov rdi, rcx
mov rcx, rdx
xor rax, rax
cld
rep stosb
mov rdi, r9
mov rax, r8

%else

%error "Unsupported architecture"

%endif
%elifdef LINUX
; argc = 2
; arg1 = buf RDI
; arg2 = size_ RSI
%if __BITS__ == 32
push edi
mov edi, [esp + 8]
mov ecx, [esp + 12]
xor eax, eax
cld
rep stosb
pop edi
mov eax, [esp + 4]
%elif __BITS__ == 64
mov r8, rdi

mov rcx, rsi
xor rax, rax
cld
rep stosb
mov rdi, r8
mov rax, r8
%else
%error "Unsupported architecture"

%endif
%else
%error "Unsupported OS"

%endif
ret
global memsetc

section .text

memsetv:
;memset_0
%ifdef WINDOWS
; argc = 2
; arg1 = buf RCX
; arg2 = size_ RDX
;rdi, rax

%if __BITS__ = 32
push edi
mov edi, [esp + 8]
mov ecx, [esp + 12]
mov eax, -1
cld
rep stosb
pop edi
mov eax, [esp + 4]

%elif __BITS__ = 64
; RCX 
mov r8, rcx
mov r9, rdi
mov rdi, rcx
mov rcx, rdx
mov rax, -1
cld
rep stosb
mov rdi, r9
mov rax, r8

%else

%error "Unsupported architecture"

%endif
%elifdef LINUX
; argc = 2
; arg1 = buf RDI
; arg2 = size_ RSI
%if __BITS__ == 32
push edi
mov edi, [esp + 8]
mov ecx, [esp + 12]
mov eax, -1
cld
rep stosb
pop edi
mov eax, [esp + 4]
%elif __BITS__ == 64
mov r8, rdi

mov rcx, rsi
mov rax, -1
cld
rep stosb
mov rdi, r8
mov rax, r8
%else
%error "Unsupported architecture"

%endif
%else
%error "Unsupported OS"

%endif
ret

%define BYTE8_ALIGN 7
memsetca:
;memsetca
%ifdef WINDOWS
; argc = 2
; arg1 = buf RCX
; arg2 = size_ RDX
;rdi, rax

%if __BITS__ = 32
test dword [esp + 8], BYTE8_ALIGN


jnz .ERROR

push edi
mov edi, [esp + 8]
mov ecx, [esp + 12]

test ecx, 3
jnz .ERROR_SIZE

shr ecx, 2
xor eax, eax

cld
rep stosd
pop edi
mov eax, [esp + 4]
ret
.ERROR_SIZE:
pop edi
.ERROR:

xor eax, eax

%elif __BITS__ = 64
; RCX 
test rcx, BYTE8_ALIGN
jnz .ERROR

mov r8, rcx
mov r9, rdi
mov rdi, rcx
mov rcx, rdx

test rcx, 7
jnz .ERROR_SIZE

shr rcx, 3
xor rax, rax

cld
rep stosq
mov rdi, r9
mov rax, r8

ret
.ERROR_SIZE:
mov rdi, r9
.ERROR:

xor rax, rax

%else

%error "Unsupported architecture"

%endif
%elifdef LINUX
; argc = 2
; arg1 = buf RDI
; arg2 = size_ RSI
%if __BITS__ == 32
test dword [esp + 8], BYTE8_ALIGN
jnz .ERROR

push edi
mov edi, [esp + 8]
mov ecx, [esp + 12]
test ecx, 3
jnz .ERROR_SIZE
shr ecx, 2
xor eax, eax

cld
rep stosd
pop edi
mov eax, [esp + 4]
ret
.ERROR_SIZE:
pop edi
.ERROR:

xor eax, eax

%elif __BITS__ == 64
test rdi, BYTE8_ALIGN
jnz .ERROR

mov r8, rdi
mov rcx, rsi

test rcx, 7
jnz .ERROR_SIZE
shr rcx, 3
xor rax, rax
cld
rep stosq
mov rdi, r8
mov rax, r8
ret
.ERROR_SIZE:
mov rdi, r8
.ERROR:

xor rax, rax

%else
%error "Unsupported architecture"

%endif
%else
%error "Unsupported OS"

%endif
ret
memalign:
%ifdef WINDOWS
%if __BITS__ = 32
mov eax, [esp + 12];DST1
and eax, 7
jz .BYTE_8BYTE_ALIGN_PROESS
and eax, 3
jz .BYTE_4BYTE_ALIGN_PROESS
and eax, 1
jz .BYTE_2BYTE_ALIGN_PROESS
mov eax, 1
    ret
.BYTE_2BYTE_ALIGN_PROESS:
mov eax, 2
ret
.BYTE_4BYTE_ALIGN_PROESS:
mov eax, 4
ret
.BYTE_8BYTE_ALIGN_PROESS:
mov eax, 8
ret

%elif __BITS__ = 64
mov rax, rcx
and rax, 7
jz .BYTE_8BYTE_ALIGN_PROESS
and rax, 3
jz .BYTE_4BYTE_ALIGN_PROESS
and rax, 1
jz .BYTE_2BYTE_ALIGN_PROESS
mov rax, 1
    ret
.BYTE_2BYTE_ALIGN_PROESS:
mov rax, 2
ret
.BYTE_4BYTE_ALIGN_PROESS:
mov rax, 4
ret
.BYTE_8BYTE_ALIGN_PROESS:
mov rax, 8
ret

%else
%error "Unsupported architecture"
%endif
%elifdef LINUX
%if __BITS__ = 32
mov eax, [esp + 12];DST1
and eax, 7
jz .BYTE_8BYTE_ALIGN_PROESS
and eax, 3
jz .BYTE_4BYTE_ALIGN_PROESS
and eax, 1
jz .BYTE_2BYTE_ALIGN_PROESS
mov eax, 1
    ret
.BYTE_2BYTE_ALIGN_PROESS:
mov eax, 2
ret
.BYTE_4BYTE_ALIGN_PROESS:
mov eax, 4
ret
.BYTE_8BYTE_ALIGN_PROESS:
mov eax, 8
ret

%elif __BITS__ = 64
mov rax, rdi
and rax, 7
jz .BYTE_8BYTE_ALIGN_PROESS
and rax, 3
jz .BYTE_4BYTE_ALIGN_PROESS
and rax, 1
jz .BYTE_2BYTE_ALIGN_PROESS
mov rax, 1
    ret
.BYTE_2BYTE_ALIGN_PROESS:
mov rax, 2
ret
.BYTE_4BYTE_ALIGN_PROESS:
mov rax, 4
ret
.BYTE_8BYTE_ALIGN_PROESS:
mov rax, 8
ret

%else
%error "Unsupported architecture"
%endif
%else
%error "Unsupported OS"

%endif

memcpya:
    
%ifdef WINDOWS
; argc = 2
; arg1 = buf RCX
; arg2 = size_ RDX
;
;rdi, rax

%if __BITS__ = 32
push esi
push edi
mov edi, [esp + 12];DST1
mov esi, [esp + 16];DST2
mov ecx, [esp + 20];SIZE

mov eax, esi
mov edx, edi
and eax, 3
and edx, 3
or eax, edx
mov edx, ecx
and edx, 3
or eax, edx


;mov al, sil
;mov ah, edl
;and al, ah
cld
jz .BYTE_4BYTE_ALIGN_PROESS

mov eax, esi
mov edx, edi
and eax, 1
and edx, 1
or eax, edx
mov edx, ecx
and edx, 1
or eax, edx

jz .BYTE_2BYTE_ALIGN_PROESS
rep movsb
pop edi
pop esi
mov eax, [esp + 4];DST1

ret
.BYTE_4BYTE_ALIGN_PROESS:
shr ecx, 2
rep movsd
pop edi
pop esi
mov eax, [esp + 4];DST1

ret
.BYTE_2BYTE_ALIGN_PROESS:
shr ecx, 1
rep movsw
pop edi
pop esi
mov eax, [esp + 4];DST1
ret

%elif __BITS__ = 64
; rcx
; rdx
; r8

mov rax, rsi
mov r9, rdi

mov rdi, rcx
mov rsi, rdx
mov rcx, r8
mov r8, rsi
and rdx, 7
and r8, 7
or dl, r8b
mov r8, rcx
and r8, 7
or dl, r8b

;mov al, sil
;mov ah, edl
;and al, ah
cld
jz .BYTE_8BYTE_ALIGN_PROESS
mov rdx, rdi
mov r8,  rsi

and rdx, 3
and r8, 3
or dl, r8b
mov r8, rcx
and r8, 3
or dl, r8b

jz .BYTE_4BYTE_ALIGN_PROESS
mov rdx, rdi
mov r8,  rsi

and rdx, 1
and r8, 1
or dl, r8b
mov r8, rcx
and r8, 1
or dl, r8b

jz .BYTE_2BYTE_ALIGN_PROESS
mov rdx, rdi

rep movsb
mov rdi, r9
mov rsi, rax
mov rax, rdx
ret
.BYTE_8BYTE_ALIGN_PROESS:
mov rdx, rdi
shr rcx, 3
rep movsq
mov rdi, r9
mov rsi, rax
mov rax, rdx

ret

.BYTE_4BYTE_ALIGN_PROESS:
mov rdx, rdi

shr rcx, 2
rep movsd
mov rdi, r9
mov rsi, rax
mov rax, rdx

ret

.BYTE_2BYTE_ALIGN_PROESS:
mov rdx, rdi
shr rcx, 1
rep movsw
mov rdi, r9

mov rsi, rax
mov rax, rdx

ret



%else

%error "Unsupported architecture"

%endif
%elifdef LINUX
; argc = 2
; arg1 = buf RDI
; arg2 = size_ RSI
%if __BITS__ == 32
push esi
push edi
mov edi, [esp + 12];DST1
mov esi, [esp + 16];DST2
mov ecx, [esp + 20];SIZE

mov eax, esi
mov edx, edi
and eax, 3
and edx, 3
or eax, edx
mov edx, ecx
and edx, 3
or eax, edx


;mov al, sil
;mov ah, edl
;and al, ah
cld
jz .BYTE_4BYTE_ALIGN_PROESS

mov eax, esi
mov edx, edi
and eax, 1
and edx, 1
or eax, edx
mov edx, ecx
and edx, 1
or eax, edx

jz .BYTE_2BYTE_ALIGN_PROESS
rep movsb
pop edi
pop esi
mov eax, [esp + 4];DST1

ret
.BYTE_4BYTE_ALIGN_PROESS:
shr ecx, 2
rep movsd
pop edi
pop esi
mov eax, [esp + 4];DST1

ret
.BYTE_2BYTE_ALIGN_PROESS:
shr ecx, 1
rep movsw
pop edi
pop esi
mov eax, [esp + 4];DST1

ret

%elif __BITS__ == 64
; rdi
; rsi
; rdx

mov rax, rdi
mov rcx, rdx
mov r8, rsi
mov r9, rdi
and r8, 7
and r9, 7
or r8b, r9b
mov r9, rcx
and r9, 7
or r8b, r9b

;mov al, sil
;mov ah, edl
;and al, ah
cld
jz .BYTE_8BYTE_ALIGN_PROESS
mov r8, rsi
mov r9, rdi
and r8, 3
and r9, 3
or r8b, r9b
mov r9, rcx
and r9, 3
or r8b, r9b

jz .BYTE_4BYTE_ALIGN_PROESS
mov r8, rsi
mov r9, rdi
and r8, 1
and r9, 1
or r8b, r9b
mov r9, rcx
and r9, 1
or r8b, r9b

jz .BYTE_2BYTE_ALIGN_PROESS
rep movsb
ret
.BYTE_8BYTE_ALIGN_PROESS:
shr rcx, 3
rep movsq

ret

.BYTE_4BYTE_ALIGN_PROESS:

shr rcx, 2
rep movsd

ret

.BYTE_2BYTE_ALIGN_PROESS:
shr rcx, 1
rep movsw

ret



%else
%error "Unsupported architecture"

%endif
%else
%error "Unsupported OS"

%endif

memswap:

%ifdef WINDOWS
; argc = 2
; arg1 = buf RCX
; arg2 = size_ RDX
;
;rdi, rax

%if __BITS__ = 32

mov ecx, [esp + 4];DST1
test ecx, ecx
jz .ERROR_SWAP_DONE; -> 0
mov ecx, [esp + 8];DST2
test ecx, ecx
jz .ERROR_SWAP_DONE; -> 0
mov ecx, [esp + 12];SIZE
push esi
mov eax, dword [esp + 8];
mov esi, dword [esp + 12];

.SWAP_LOOP:
    ;cmp eax, ecx
    ; SIZE == 1
    ; ADDRESS = 0~1
    test ecx, ecx
    jz .SWAP_DONE
    mov dl, byte [eax];
    mov dh, byte [esi];
    mov byte [eax], dh;
    mov byte [esi], dl;
    ;inc eax
    inc eax
    inc esi
    dec ecx
jmp .SWAP_LOOP

.ERROR_SWAP_DONE:
xor eax, eax
ret
.SWAP_DONE:
mov eax, 1
pop esi
ret

%elif __BITS__ = 64

test rcx, rcx
jz .ERROR_SWAP_DONE; -> 0
test rdx, rdx
jz .ERROR_SWAP_DONE; -> 0
.SWAP_LOOP:
    ;cmp eax, ecx
    ; SIZE == 1
    ; ADDRESS = 0~1
    test r8, r8
    jz .SWAP_DONE
    mov al, byte [rcx];
    mov ah, byte [rdx];
    mov byte [rcx], ah;
    mov byte [rdx], al;
    ;inc eax
    inc rcx
    inc rdx
    dec r8
jmp .SWAP_LOOP

.ERROR_SWAP_DONE:
xor rax, rax
ret
.SWAP_DONE:
mov rax, 1
ret

%else

%error "Unsupported architecture"

%endif
%elifdef LINUX
; argc = 2
; arg1 = buf RDI
; arg2 = size_ RSI
%if __BITS__ == 32


mov ecx, [esp + 4];DST1
test ecx, ecx
jz .ERROR_SWAP_DONE; -> 0
mov ecx, [esp + 8];DST2
test ecx, ecx
jz .ERROR_SWAP_DONE; -> 0
mov ecx, [esp + 12];SIZE
push esi
mov eax, dword [esp + 8];
mov esi, dword [esp + 12];

.SWAP_LOOP:
    ;cmp eax, ecx
    ; SIZE == 1
    ; ADDRESS = 0~1
    test ecx, ecx
    jz .SWAP_DONE
    mov dl, byte [eax];
    mov dh, byte [esi];
    mov byte [eax], dh;
    mov byte [esi], dl;
    ;inc eax
    inc eax
    inc esi
    dec ecx
jmp .SWAP_LOOP

.ERROR_SWAP_DONE:
xor eax, eax
ret
.SWAP_DONE:
mov eax, 1
pop esi
ret

%elif __BITS__ == 64
test rdi, rdi
jz .ERROR_SWAP_DONE; -> 0
test rsi, rsi
jz .ERROR_SWAP_DONE; -> 0
.SWAP_LOOP:
    ;cmp eax, ecx
    ; SIZE == 1
    ; ADDRESS = 0~1
    test rdx, rdx
    jz .SWAP_DONE
    mov al, byte [rdi];
    mov ah, byte [rsi];
    mov byte [rdi], ah;
    mov byte [rsi], al;
    ;inc eax
    inc rdi
    inc rsi
    dec rdx
jmp .SWAP_LOOP



.ERROR_SWAP_DONE:
xor rax, rax
ret
.SWAP_DONE:
mov rax, 1
ret

%else
%error "Unsupported architecture"

%endif
%else
%error "Unsupported OS"

%endif