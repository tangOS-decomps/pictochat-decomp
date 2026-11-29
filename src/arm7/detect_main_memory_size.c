// decomp: module=arm7 addr=0x022c011c name=detect_main_memory_size
// flags: -noThumb
// HAND-ASM PRIMITIVE: crt0 helper run before any stack frame exists. Probes the
// main-memory mirrors with word loads from halfword-aligned addresses, a
// shape no C spelling produces.
//
// Copies the SCFG state into the shared area at 0x02fffdf0, then writes 1, 2,
// 4 or 8 to the memory checker halfword at 0x02fffffa according to where the
// first mirror of it shows up (bit 15 set when 0x04004700 reads 0x8000 under
// mask 0xa000).
asm void detect_main_memory_size(void)
{
        ldr     r2, =0x04004008
        ldr     r0, [r2]
        tst     r0, #0x80000000
        beq     @copy
        ldr     r2, =0x0380ffc0
        ldr     r3, =0x04004024
        ldrh    r0, [r3]
        strh    r0, [r2, #8]
        ldr     r3, =0x04004006
        ldrb    r0, [r3]
        ldr     r3, =0x04004004
        ldrh    r1, [r3]
        and     r1, r1, #0x80
        orr     r0, r0, r1, lsr #1
        strb    r0, [r2, #9]
@copy:
        ldr     r2, =0x0380ffc0
        ldr     r3, =0x02fffdf0
        ldr     r0, [r2, #4]
        str     r0, [r3]
        ldrh    r0, [r2, #8]
        strh    r0, [r3, #4]

        mov     r1, #0
        ldr     r2, =0x02fffffa
        sub     r3, r2, #0x400000
@1:
        strh    r1, [r2]
        ldrh    r12, [r3]
        cmp     r1, r12
        bne     @2
        add     r1, r1, #1
        cmp     r1, #2
        bne     @1
        mov     r0, #1
        b       @done
@2:
        mov     r1, #0
        sub     r3, r3, #0x400000
@3:
        strh    r1, [r2]
        ldr     r12, [r3]
        cmp     r1, r12
        bne     @4
        add     r1, r1, #1
        cmp     r1, #2
        bne     @3
        mov     r0, #2
        b       @done
@4:
        mov     r1, #0
        add     r3, r2, #0x0b000000
@5:
        strh    r1, [r2]
        ldr     r12, [r3]
        cmp     r1, r12
        movne   r0, #4
        bne     @done
        add     r1, r1, #1
        cmp     r1, #2
        bne     @5
        mov     r0, #8
@done:
        ldr     r3, =0x04004700
        ldrh    r1, [r3]
        and     r1, r1, #0xa000
        cmp     r1, #0x8000
        orreq   r0, r0, #0x8000
        strh    r0, [r2]
        bx      lr
}
