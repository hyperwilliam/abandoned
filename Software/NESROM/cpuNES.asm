.inesprg 1
.ineschr 0
.inesmap 0
.inesmir 0

;;;;;;;;;;;;;;;;

.prg 0

;;;;;;;;

; if the test passes, memory locations 0x00 and 0x01 should be zero
; if the test fails, memory location 0x00 will contain the test that failed

; here's a list of 0x00 values.

; 0: Failed in early tests if memory 0x01 contains nonzero, otherwise passed!
; 1: Failed in Arithmetic test.
; 2: Failed in Shift Test.

; and memory location 0x01 will contain the instruction that failed.

RESET: ; Test relies on basic LDA/STA functionality.
    CLD
    STA $00
    STA $01
    CLC
    BCC pass_bcc
    LDA #$01
    STA $01
    JMP halt
    pass_bcc:
 
    SEC
    BCS pass_bcs
    LDA #$02
    STA $01
    JMP halt
    pass_bcs:
 
    LDA #$00
    BEQ pass_beq
    LDA #$03
    STA $01
    JMP halt
    pass_beq:
 
    LDA #$01
    BNE pass_bne
    LDA #$04
    STA $01
    JMP halt
    pass_bne:

    LDA #$80
    BMI pass_bmi
    LDA #$05
    STA $01
    JMP halt
    pass_bmi:

    LDA #$00
    BPL pass_bpl
    LDA #$06
    STA $01
    JMP halt
    pass_bpl:
 
    CLV
    BVC pass_bvc
    LDA #$07
    STA $01
    JMP halt
    pass_bvc:
    ; Anyways, Here's a CMP opcode test, of which prepares for the STACK opcode test.
    ; instructions like these will have 3 test cases.
    LDX #$81
    CPX #$81
    BNE fail_cpx
    BMI fail_cpx
    BCC fail_cpx
    LDX #$B5
    CPX #$9C ;D
    BEQ fail_cpx
    BMI fail_cpx
    BCC fail_cpx
    LDX #$55
    CPX #$AA
    BEQ fail_cpx
    BPL fail_cpx
    BCS fail_cpx
    JMP pass_cpx
    fail_cpx:
    LDA #$08
    STA $01
    JMP halt
    pass_cpx:

    ; Nice, but JAUUUST incase....
    LDY #$33
    CPY #$33
    BNE fail_cpy
    BMI fail_cpy
    BCC fail_cpy
    LDY #$9C
    CPY #$B5 ;D
    BEQ fail_cpy
    BPL fail_cpy
    BCS fail_cpy
    LDY #$AA
    CPY #$55
    BEQ fail_cpy
    BMI fail_cpy
    BCC fail_cpy
    JMP continue
    fail_cpy:
    LDA #$09
    STA $01
    JMP halt

    halt:
    JMP halt

    continue:
    LDA #$C7
    PHA
    PLP
    BCC fail_stack
    BPL fail_stack
    BNE fail_stack
    BVC fail_stack
    PHP
    PLA
    STA $FF
    LDX $FF
    CPX #$E7 ; it works like a compare instruction test :)
    BEQ fail_stack
    BMI fail_stack
    BCC fail_stack
    JMP pass_stack
    fail_stack:
    LDA #$0A
    STA $01
    JMP halt_b
    pass_stack:

    ; transfer opcodes test
    LDA #$82
    TAX
    BPL fail_transfer
    BEQ fail_transfer
    LDA #$0
    TAY
    BMI fail_transfer
    BNE fail_transfer
    TYA
    EOR #$FD ; ... not sure if i should leave this opcode for it's own dedicated test, but EOR with 0xFF is basically a logical NOT.
    BPL fail_transfer ; why not test the Opcode?
    BEQ fail_transfer
    TAX
    BPL fail_transfer
    BEQ fail_transfer
    CPX #$FD
    BMI fail_transfer
    BCC fail_transfer
    BNE fail_transfer
    TXS
    PHA
    TSX
    CPX #$FC
    BMI fail_transfer
    BCC fail_transfer
    BNE fail_transfer
    TXA
    BPL fail_transfer
    BEQ fail_transfer
    TAY
    CPY #$FC
    BMI fail_transfer
    BCC fail_transfer
    BNE fail_transfer
    JMP pass_transfer
    fail_transfer:
    LDA #$0B
    STA $01
    JMP halt_b
    pass_transfer:
    ; Passed the early tests, now the REAL test begins. but first i'll check the NOP opcode.
    NOP
    CPY #$FC
    BNE diff_state
    CPX #$FC
    BNE diff_state
    TAX
    CPX #$FC
    BNE diff_state
    JMP check_passed
    diff_state:
    LDA #$0C
    STA $01
    JMP halt_b
    check_passed:
    LDA #$01
    STA $00

    ; Arithmetic Test: ADC
    LDA #$FC
    SEC
    ADC #$3 
    BCC fail_adc
    BNE fail_adc
    BVS fail_adc
    BMI fail_adc
    TAX
    CPX #$00
    BCC fail_adc
    BNE fail_adc
    BMI fail_adc
    JMP pass_adc
    fail_adc:
    LDA #$01
    STA $01
    JMP halt_b
    pass_adc:
 
    ; Arithmetic Test: SBC
    LDA #$3
    SEC
    SBC #$FC
    BCS fail_sbc
    BEQ fail_sbc
    BVS fail_sbc
    BMI fail_sbc
    TAX
    CPX #$07
    BCC fail_sbc
    BNE fail_sbc
    BMI fail_sbc
    JMP pass_sbc
    fail_sbc:
    LDA #$02
    STA $01
    JMP halt_b
    pass_sbc:
 
    ; Arithmetic Test: INC
    LDA #$FF
    STA $10
    INC $10
    BNE fail_inc
    BMI fail_inc
    INC $10
    BEQ fail_inc
    BMI fail_inc
    LDA #$7F
    STA $10
    INC $10
    BEQ fail_inc
    BPL fail_inc
    JMP pass_inc
    fail_inc:
    LDA #$03
    STA $01
    JMP halt_b
    pass_inc:

    ; Arithmetic Test: DEC
    LDA #$00
    STA $10
    DEC $10
    BEQ fail_dec
    BPL fail_dec
    LDA #$33
    STA $10
    DEC $10
    BEQ fail_dec
    BMI fail_dec
    LDA #$AA
    STA $10
    DEC $10
    BEQ fail_dec
    BPL fail_dec
    JMP pass_dec
    fail_dec:
    LDA #$04
    STA $01
    JMP halt_b
    pass_dec:

    ; Arithmetic Test: INX
    LDX #$FF
    INX
    BNE fail_inx
    BMI fail_inx
    LDX #$AA
    INX
    BEQ fail_inx
    BPL fail_inx
    LDX #$55
    INX
    BEQ fail_inx
    BMI fail_inx
    JMP pass_inx
    fail_inx:
    LDA #$05
    STA $01
    JMP halt_b
    pass_inx:

    ; Arithmetic Test: DEX
    LDX #$22
    DEX
    BEQ fail_dex
    BMI fail_dex
    LDX #$9F
    DEX
    BEQ fail_dex
    BPL fail_dex
    LDX #$1
    DEX
    BNE fail_dex
    BMI fail_dex
    JMP pass_dex
    fail_dex:
    LDA #$06
    STA $01
    JMP halt_b
    pass_dex:

    ; Arithmetic Test: INY
    LDY #$FF
    INY
    BNE fail_iny
    BMI fail_iny
    LDY #$34
    INY
    BEQ fail_iny
    BMI fail_iny
    LDY #$7F
    INY
    BEQ fail_iny
    BPL fail_iny
    JMP pass_iny
    fail_iny:
    LDA #$07
    STA $01
    JMP halt_b
    pass_iny:

    ; Arithmetic Test: DEY
    LDY #$80
    DEY
    BEQ fail_dey
    BMI fail_dey
    LDY #$9F
    DEY
    BEQ fail_dey
    BPL fail_dey
    LDY #$1
    DEY
    BNE fail_dey
    BMI fail_dey
    JMP pass_dey
    fail_dey:
    LDA #$08
    STA $01
    JMP halt_b
    pass_dey:
    LDA #$02
    STA $00

    ; Shift Test: ASL
    ; This test wont compare all flags from the CMP opcodes.
    LDA #$1F
    STA $10
    ASL $10
    LDX $10
    CPX #$3E
    BNE fail_asl

    LDA $10
    ASL $10
    LDX $10
    CPX #$7C
    BNE fail_asl

    LDA $10
    ASL $10
    LDX $10
    CPX #$F8
    BNE fail_asl
    JMP pass_asl
    fail_asl:
    LDA #$01
    STA $01
    JMP halt_b
    pass_asl:

    ; Shift Test: LSR
    ; This test wont compare all flags from the CMP opcodes.
    LDA #$F8
    STA $10
    LSR $10
    LDX $10
    CPX #$7C
    BNE fail_lsr

    LDA $10
    LSR $10
    LDX $10
    CPX #$3E
    BNE fail_lsr

    LDA $10
    LSR $10
    LDX $10
    CPX #$1F
    BNE fail_lsr
    JMP pass_lsr
    fail_lsr:
    LDA #$02
    STA $01
    JMP halt_b
    pass_lsr:

    halt_b:
      JMP halt_b

;;;;;;;;
NMI:
    RTI
vblankwait:
    BIT $2002
    BPL vblankwait
    RTS
;;;;;;;;

.org $FFFA

    .dw NMI
    .dw RESET
    .dw 0
