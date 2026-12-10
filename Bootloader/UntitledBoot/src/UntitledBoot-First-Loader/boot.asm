
; UntitledBoot x86Stage Loader, DO NOT LEAK!
; Development Started Around 2026 November 2nd at 16:05:20...
; i cant believe i have to deal with assembly again.
%include "src/UntitledBoot-First-Loader/asmdefs.inc"
%macro debug 1
  %if DEBUG_LEVEL > 0
    mov si, %1
    call print
  %endif
%endmacro
org 0x7c00
bits 16

entry:
  cli
  cld
  xor ax, ax
  mov es, ax
  mov ds, ax
  mov ss, ax
  mov fs, ax
  mov gs, ax
  mov [bootdrive], dl
  mov sp, regvals
  popa
  mov sp, bp
  jmp 0:init
init:
  debug version
  debug linebreak

  jmp short $

print:
  lodsb
  mov ah, 0x0E
  or al, 0
  jz .end
  int 10h
  jmp print
  .end:
  ret
%if DEBUG_LEVEL > 0
  linebreak: db 13, 10, 0
  version: 
    db "UntitledBoot-0 ", BUILD_TYPE, " Build!", 0
  diskload:
    db "Loading From Startup Disk", 0
  dot:
    db ".", 0

%endif
bootdrive: db 0
regvals: ; used by POPFW in entry to quickly set registers
dw 0x0000
dw 0x0000
dw 0x7C00 ; this is the BP register, in entry whatever value is here is transferred to SP.
dw 0x0000
dw 0x0010
dw 0x0000
dw 0x0000
dw 0x0000
times 510-($-$$) hlt
dw 0xAA55
