// decomp: module=main addr=0x02000d3c name=INITi_CpuClear32
asm void INITi_CpuClear32(register unsigned long data, register void *dest, register unsigned long size)
{
    add     ip, r1, r2
loop:
    cmp     r1, ip
    stmltia r1!, {r0}
    blt     loop
    bx      lr
}
