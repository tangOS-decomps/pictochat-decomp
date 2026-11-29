//cpp
// decomp: module=unk_autoload_0 addr=0x02335dec name=_ll_mul
// flags: -noThumb
#include "include/nds/types.h"
// Compiler-runtime 64x64 multiply (low 64 bits); mwcc calls it for both
// signed and unsigned long long products. Hand-written library code:
// the odd three-register frame and the pop-then-bx exit are not what the
// compiler emits for the same C (it gives push {r3, lr} and pop {r3, pc}).
extern "C" asm u64 _ll_mul(u64 a, u64 b)
{
    stmfd sp!, {r4, r5, lr}
    umull r5, r4, r0, r2
    mla r4, r0, r3, r4
    mla r4, r2, r1, r4
    mov r1, r4
    mov r0, r5
    ldmfd sp!, {r4, r5, lr}
    bx lr
}
