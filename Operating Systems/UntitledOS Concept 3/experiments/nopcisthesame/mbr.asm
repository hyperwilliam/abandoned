;=====================================
; nasmw boot.asm -f bin -o boot.bin
; partcopy boot.bin 0 200 -f0

[ORG 0x7c00]      ; add to offsets
   mov sp, 0x5000
   pushf
   push di
   push si
   push bp
   push dx
   push cx
   push bx
   push ax
   xor ax, ax    ; make it zero
   mov ds, ax   ; DS=0
   mov ss, ax   ; stack starts at 0
   mov al, 0x03
   int 0x10
   ;mov sp, 0x9c00   ; 2000h past code start

   cld

   mov ax, 0xb800   ; text video memory
   mov es, ax

   mov si, msg   ; show text string
   call sprint
   mov si, axr   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint
   
   mov ax, 0xb800   ; look at video mem
   mov gs, ax
   mov bx, 0x0000   ; 'W'=57 attrib=0F
   mov ax, [gs:bx]
   pop ax
   mov  word [reg16], ax ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, bxr   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint

   pop bx
   mov  word [reg16], bx ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, cxr   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint

   pop cx
   mov  word [reg16], cx ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, dxr   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint

   pop dx
   mov  word [reg16], dx ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, bpr   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint

   pop bp
   mov  word [reg16], bp ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, sir   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint

   pop ax
   mov  word [reg16], ax ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, dir   ; show text string
   call sprint
   mov si, rv   ; show text string
   call sprint

   pop di
   mov  word [reg16], di ;look at register
   call printreg16

   mov si, newln   ; show text string
   call sprint
   mov si, flag   ; show text string
   call sprint

   pop di
   mov  word [reg16], di ;look at register
   call printreg16
hang:
   jmp hang

;----------------------
dochar:   call cprint         ; print one character
sprint:   lodsb      ; string char to AL
   cmp al, 0x1A
   jz .alt
   or al, al
   jne dochar   ; else, we're done
   ret
   .alt:
   add byte [ypos], 1   ;down one row
   mov byte [xpos], 0   ;back to left
   ret
cprint:   mov ah, 0x0F   ; attrib = white on black
   mov cx, ax    ; save char/attribute
   movzx ax, byte [ypos]
   mov dx, 160   ; 2 bytes (char/attrib)
   mul dx      ; for 80 columns
   movzx bx, byte [xpos]
   shl bx, 1    ; times 2 to skip attrib

   mov di, 0        ; start of video memory
   add di, ax      ; add y offset
   add di, bx      ; add x offset

   mov ax, cx        ; restore char/attribute
   stosw              ; write char/attribute
   add byte [xpos], 1  ; advance to right

   ret

;------------------------------------

printreg16:
   mov di, outstr16
   mov ax, [reg16]
   mov si, hexstr
   mov cx, 4   ;four places
hexloop:
   rol ax, 4   ;leftmost will
   mov bx, ax   ; become
   and bx, 0x0f   ; rightmost
   mov bl, [si + bx];index into hexstr
   mov [di], bl
   inc di
   dec cx
   jnz hexloop

   mov si, outstr16
   call sprint

   ret

;------------------------------------

xpos   db 0
ypos   db 0
hexstr   db '0123456789ABCDEF'
outstr16   db '0000', 0  ;register value string
reg16   dw    0  ; pass values to printreg16
msg   db "No Computer is the same - quick 512 byte demo",0x1A, 0,
newln db 0x1A, 0
axr db "AX", 0
bxr db "BX", 0
cxr db "CX", 0
dxr db "DX", 0
bpr db "BP", 0
sir db "SI", 0
dir db "DI", 0
flag db "FLAGS"
rv db " Register Value: 0x", 0
times 510-($-$$) db 0
db 0x55
db 0xAA
;==================================