// flags: -O4,p -noThumb
#include "include/nds/types.h"

// Soft-float double compare: returns a < b. A NaN operand returns 0 with the
// carry flag set so a flag-reading caller also sees "not less".
asm int _dls(double a, double b)
{
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs a_maxexp
    cmn ip, r3, lsl #1
    bhs b_maxexp
finite:
    orrs ip, r3, r1
    bmi negative
    cmp r1, r3
    cmpeq r0, r2
    movlo r0, #1
    movhs r0, #0
    bx lr
unordered:
    mov r0, #0
    mrs ip, cpsr
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
negative:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bne reversed
    mrs ip, cpsr
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bxeq lr
reversed:
    cmp r3, r1
    cmpeq r2, r0
    movlo r0, #1
    movhs r0, #0
    bx lr
a_maxexp:
    bne unordered
    cmp r0, #0
    bhi unordered
    cmn ip, r3, lsl #1
    blo finite
b_maxexp:
    bne unordered
    cmp r2, #0
    bhi unordered
    b finite
}

// Soft-float double compare: returns a == b, treating +0 and -0 as equal.
// A NaN operand returns 0 with the zero flag cleared.
asm int _deq(double a, double b)
{
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs a_maxexp
    cmn ip, r3, lsl #1
    bhs b_maxexp
finite:
    orrs ip, r3, r1
    bmi negative
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    movne r0, #0
    bx lr
unordered:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x40000000
    msr cpsr_f, ip
    bx lr
negative:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    movne r0, #0
    bx lr
a_maxexp:
    bne unordered
    cmp r0, #0
    bhi unordered
    cmn ip, r3, lsl #1
    blo finite
b_maxexp:
    bne unordered
    cmp r2, #0
    bhi unordered
    b finite
}
