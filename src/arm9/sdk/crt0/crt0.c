// flags: -O4,p -noThumb
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/crt0.h"

// crt0 entry point: wait for VBlank line 0, set up the CP15 protection regions, carve the
// IRQ/SVC/SYS stacks out of DTCM, clear DTCM/palette/OAM, unpack and autoload the modules,
// clear BSS, install the IRQ handler, then jump to NitroMain.

extern unsigned long _start_ModuleParams[];
extern void do_autoload(void);
extern void init_cp15(void);
extern void _fp_init(void);
extern void NitroStartUp(void);
extern void __call_static_initializers(void);
extern void NitroMain(void);

asm void _start(void)
{
    mov     ip, #0x4000000
    str     ip, [ip, #0x208]
wait_vcount:
    ldrh    r0, [ip, #6]
    cmp     r0, #0
    bne     wait_vcount
    bl      init_cp15
    mov     r0, #0x13
    msr     cpsr_c, r0
    ldr     r0, =0x03000000
    add     r0, r0, #0x3fc0
    mov     sp, r0
    mov     r0, #0x12
    msr     cpsr_c, r0
    ldr     r0, =0x03000000
    add     r0, r0, #0x3fc0
    sub     r0, r0, #0x40
    sub     sp, r0, #4
    tst     sp, #4
    subeq   sp, sp, #4
    ldr     r1, =0x1000
    sub     r1, r0, r1
    mov     r0, #0x1f
    msr     cpsr_fsxc, r0
    sub     sp, r1, #4
    tst     sp, #4
    subne   sp, sp, #4
    mov     r0, #0
    ldr     r1, =0x03000000
    mov     r2, #0x4000
    bl      INITi_CpuClear32
    mov     r0, #0
    ldr     r1, =0x05000000
    mov     r2, #0x400
    bl      INITi_CpuClear32
    mov     r0, #0x200
    ldr     r1, =0x07000000
    mov     r2, #0x400
    bl      INITi_CpuClear32
    ldr     r1, =_start_ModuleParams
    ldr     r0, [r1, #0x14]
    bl      MIi_UncompressBackward
    bl      do_autoload
    ldr     r0, =_start_ModuleParams
    ldr     r1, [r0, #0xc]
    ldr     r2, [r0, #0x10]
    mov     r3, r1
    mov     r0, #0
clear_bss:
    cmp     r1, r2
    strlo   r0, [r1], #4
    blo     clear_bss
    bic     r1, r3, #0x1f
flush_bss:
    mcr     p15, 0, r0, c7, c10, 4
    mcr     p15, 0, r1, c7, c5, 1
    mcr     p15, 0, r1, c7, c14, 1
    add     r1, r1, #0x20
    cmp     r1, r2
    blt     flush_bss
    ldr     r1, =0x02FFFF9C
    str     r0, [r1]
    ldr     r1, =0x03000000
    add     r1, r1, #0x3fc0
    add     r1, r1, #0x3c
    ldr     r0, =OS_IrqHandler
    str     r0, [r1]
    bl      _fp_init
    bl      NitroStartUp
    blx     __call_static_initializers
    ldr     r1, =NitroMain
    ldr     lr, =0x023FEE00
    bx      r1
}

asm void INITi_CpuClear32(register u32 data, register void *destp, register u32 size)
{
    add     ip, r1, r2
loop:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     loop
    bx      lr
}

// Backward in-place LZ77 decompressor that crt0 runs over the compressed static module,
// flushing the unpacked range from the data cache when done.

asm void MIi_UncompressBackward(void)
{
    cmp     r0, #0
    beq     done
    stmdb   sp!, {r4, r5, r6, r7}
    ldmdb   r0, {r1, r2}
    add     r2, r0, r2
    sub     r3, r0, r1, lsr #24
    bic     r1, r1, #0xff000000
    sub     r1, r0, r1
    mov     r4, r2
next_flags:
    cmp     r3, r1
    ble     flush_setup
    ldrb    r5, [r3, #-1]!
    mov     r6, #8
next_bit:
    subs    r6, r6, #1
    blt     next_flags
    tst     r5, #0x80
    bne     backref
    ldrb    r0, [r3, #-1]!
    strb    r0, [r2, #-1]!
    b       advance_flags
backref:
    ldrb    ip, [r3, #-1]!
    ldrb    r7, [r3, #-1]!
    orr     r7, r7, ip, lsl #8
    bic     r7, r7, #0xf000
    add     r7, r7, #2
    add     ip, ip, #0x20
copy_backref:
    ldrb    r0, [r2, r7]
    strb    r0, [r2, #-1]!
    subs    ip, ip, #0x10
    bge     copy_backref
advance_flags:
    cmp     r3, r1
    mov     r5, r5, lsl #1
    bgt     next_bit
flush_setup:
    mov     r0, #0
    bic     r3, r1, #0x1f
flush_line:
    mcr     p15, 0, r0, c7, c10, 4
    mcr     p15, 0, r3, c7, c5, 1
    mcr     p15, 0, r3, c7, c14, 1
    add     r3, r3, #0x20
    cmp     r3, r4
    blt     flush_line
    ldmia   sp!, {r4, r5, r6, r7}
done:
    bx      lr
}

// Walk the autoload table: copy each block to its load address, zero its BSS, and
// flush that range from the data cache.
extern void _start_AutoloadDoneCallback(void);

asm void do_autoload(void)
{
    ldr     r0, =_start_ModuleParams
    ldr     r1, [r0]
    ldr     r2, [r0, #4]
    ldr     r3, [r0, #8]
next_block:
    cmp     r1, r2
    beq     done
    ldr     r5, [r1], #4
    ldr     r7, [r1], #4
    add     r6, r5, r7
    mov     r4, r5
copy:
    cmp     r4, r6
    ldrmi   r7, [r3], #4
    strmi   r7, [r4], #4
    bmi     copy
    ldr     r7, [r1], #4
    add     r6, r4, r7
    mov     r7, #0
clear:
    cmp     r4, r6
    strlo   r7, [r4], #4
    blo     clear
    bic     r4, r5, #0x1f
flush:
    mcr     p15, 0, r7, c7, c10, 4
    mcr     p15, 0, r4, c7, c5, 1
    mcr     p15, 0, r4, c7, c14, 1
    add     r4, r4, #0x20
    cmp     r4, r6
    blt     flush
    b       next_block
done:
    b       _start_AutoloadDoneCallback
}

// Program the eight MPU regions, the DTCM/ITCM windows and the cache/write-buffer
// policies, then switch the MPU, caches and TCMs on.
asm void init_cp15(void)
{
    mrc     p15, 0, r0, c1, c0, 0
    ldr     r1, =0x000F9005
    bic     r0, r0, r1
    mcr     p15, 0, r0, c1, c0, 0
    mov     r0, #0
    mcr     p15, 0, r0, c7, c5, 0
    mcr     p15, 0, r0, c7, c6, 0
    mcr     p15, 0, r0, c7, c10, 4
    ldr     r0, =0x04000033
    mcr     p15, 0, r0, c6, c0, 0
    ldr     r0, =0x02000031
    mcr     p15, 0, r0, c6, c1, 0
    ldr     r0, =0x027FF017
    mcr     p15, 0, r0, c6, c2, 0
    ldr     r0, =0x08000035
    mcr     p15, 0, r0, c6, c3, 0
    ldr     r0, =0x03000000
    orr     r0, r0, #0x1a
    orr     r0, r0, #1
    mcr     p15, 0, r0, c6, c4, 0
    ldr     r0, =0x0100002F
    mcr     p15, 0, r0, c6, c5, 0
    ldr     r0, =0xFFFF001D
    mcr     p15, 0, r0, c6, c6, 0
    ldr     r0, =0x02FFF017
    mcr     p15, 0, r0, c6, c7, 0
    mov     r0, #0x20
    mcr     p15, 0, r0, c9, c1, 1
    ldr     r0, =0x03000000
    orr     r0, r0, #0xa
    mcr     p15, 0, r0, c9, c1, 0
    mov     r0, #0x4a
    mcr     p15, 0, r0, c2, c0, 1
    mov     r0, #0x4a
    mcr     p15, 0, r0, c2, c0, 0
    mov     r0, #0xa
    mcr     p15, 0, r0, c3, c0, 0
    ldr     r0, =0x05101011
    mcr     p15, 0, r0, c5, c0, 3
    ldr     r0, =0x15111111
    mcr     p15, 0, r0, c5, c0, 2
    mrc     p15, 0, r0, c1, c0, 0
    ldr     r1, =0x0005707D
    orr     r0, r0, r1
    mcr     p15, 0, r0, c1, c0, 0
    bx      lr
}

void NitroStartUp(void)
{
}
