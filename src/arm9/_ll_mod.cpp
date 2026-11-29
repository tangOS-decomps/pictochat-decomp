//cpp
// decomp: module=unk_autoload_0 addr=0x02335be4 name=_ll_mod
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime signed 64-bit modulo entry. It sets
// r4 to the dividend's sign with bit 0 set (return the remainder) and joins
// _ll_sdiv just after its own sign setup; that branch was resolved inside the
// original library object and carries no relocation, so it is a raw word.
extern "C" asm void _ll_mod(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #1
    DCD 0xea000003
}
