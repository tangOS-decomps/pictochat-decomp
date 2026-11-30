// decomp: module=main addr=0x02000c00 name=_start
// crt0 entry point: wait for VBlank line 0, set up the CP15 protection regions, carve the
// IRQ/SVC/SYS stacks out of DTCM, clear DTCM/palette/OAM, unpack and autoload the modules,
// clear BSS, install the IRQ handler, then jump to NitroMain.
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"

extern unsigned long _start_ModuleParams[];
extern void INITi_CpuClear32(u32 data, void *dest, u32 size);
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
