//cpp
// decomp: module=unk_autoload_0 addr=0x02335da4 name=_ll_udiv
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit unsigned divide entry. It
// clears the remainder flag in r4 and joins the shared body two words into
// _ull_mod; that branch was resolved inside the original library object and
// carries no relocation, so it is kept as its raw instruction word.
extern "C" asm void _ll_udiv(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #0
    DCD 0xea000001
}
