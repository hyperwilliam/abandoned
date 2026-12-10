org 0x500
bits 16
debug equ 1

%macro debug 1
  %if debug
  mov si, ub
  call sendcon
  mov si, %1
  call sendcon
  %endif
%endmacro
bits 32
%macro debug32 1
  %if debug
  mov esi, ub
  call sendcon32
  mov esi, %1
  call sendcon32
  %endif
%endmacro
bits 16
%macro reset 0
xor ax, ax
xor bx, bx
xor cx, cx
xor dx, dx
xor bp, bp
xor si, si
xor di, di
mov ds, ax
mov ss, ax
mov es, ax
push ax
popf
mov sp, 0x7c00
%endmacro



main:
reset
debug msg
mov ds, bp
lgdt [gdt]
mov eax, cr0
or al, 1
mov cr0, eax
jmp 0x08:.init32
bits 32
.init32:
mov ax, 0x10
mov es, ax
mov ss, ax
mov ds, ax
mov fs, ax
mov gs, ax
debug32 prt
call geta20
skipa20:
debug32 biosa20
.posta20:
jmp short $
geta20:
pushad
mov edi,0x112345  ;odd megabyte address.
mov esi,0x012345  ;even megabyte address.
mov [esi],esi     ;making sure that both addresses contain diffrent values.
mov [edi],edi     ;(if A20 line is cleared the two pointers would point to the address 0x012345 that would contain 0x112345 (edi))
cmpsd             ;compare addresses to see if the're equivalent.
popad
jne skipa20        ;if not equivalent , A20 line is set.
ret               ;if equivalent , the A20 line is cleared.

bits 16
gdt:
dw .finish - .null
dd .null
.null:
dq 0
.kerncode: ; i use less ram - this will cause good optimisation, even though i probably wont be running apps any time soon!
dw 0xFFFF 
dw 0
db 0
db 10011010b
db 11001111b
db 0
.kerndata:
dw 0xFFFF 
dw 0
db 0
db 10010010b
db 11001111b
db 0
.finish:

%if debug
sendcon:
lodsb
cmp al, 0x1A
jz .finish
or al, al
jz .end
out 0xE9, al
jmp sendcon
.end:
ret
.finish:
mov al, 0x0A
out 0xE9, al
ret
ub db "UB: ", 0
msg db "Initialised!", 0x1A
a20 db "Enabling A20 Line.", 0x1A
a20fail db "Failed to enable A20!", 0x1A
biosa20 db "A20 Line was already enabled by BIOS :)", 0x1A
a20enb db "A20 Line enabled!", 0x1A
prt db "Entered 32-Bit Mode!", 0x1A
bits 32

sendcon32:
lodsb
cmp al, 0x1A
jz .finish
or al, al
jz .end
out 0xE9, al
jmp sendcon
.end:
ret
.finish:
mov al, 0x0A
out 0xE9, al
ret

bits 16
%endif
times 2048-($-$$) db 0
