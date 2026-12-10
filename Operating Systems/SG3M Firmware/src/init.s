.global _start
_start:
    ldr sp, =STACK_TOP
    bl init
1:
    b 1b

.size _start, . - _start
