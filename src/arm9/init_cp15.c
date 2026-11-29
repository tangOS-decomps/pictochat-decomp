// decomp: module=main addr=0x02000e78 name=init_cp15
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
