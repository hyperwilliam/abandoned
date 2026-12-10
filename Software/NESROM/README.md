# 'NESROM'
So, this program is some 6502 Assembly, writes to memory locations 0x00 and 0x01, if those memory locations are zero, the test passed, if not, then it's the failed test number

## Error codes

0000: not an error code, it passed.

0001-0007: failed branching instruction tests

0008: failed the 'Compare X Register' opcode

0009: failed the 'Compare Y Register' opcode

000A: failed the 'Stack instructions' Test

000B: failed the 'Transfer Instructions' test

000C: failed the 'NOP Instruction' Test

0100-0108: Various Arithmetic tests (ADC, SBC, INC, DEC, INX, INY...)

0200-0202: Shift opcode tests

anyways, that's all.

i made this one, because NESTEST logs were too difficult to compare, for some reason.