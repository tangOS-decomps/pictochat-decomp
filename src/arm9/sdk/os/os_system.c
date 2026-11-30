// flags: -O4,p -noThumb
#include "include/nds/types.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/os_irq.h"
#include "include/nitro/os/systemCall.h"

// Clears the IRQ mask bit in CPSR and returns its previous state.
asm u32 OS_EnableInterrupts(void)
{
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

// Sets the IRQ mask bit in CPSR and returns its previous state.
asm u32 OS_DisableInterrupts(void)
{
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}

// Puts back an IRQ mask state returned by OS_DisableInterrupts.
asm u32 OS_RestoreInterrupts(u32 state)
{
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}

// Masks both IRQ and FIQ and returns their previous state.
asm u32 OS_DisableInterrupts_IrqAndFiq(void)
{
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}

// Puts back an IRQ/FIQ mask state.
asm u32 OS_RestoreInterrupts_IrqAndFiq(u32 state)
{
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}

// Hand-written asm, like OS_DisableInterrupts / OS_RestoreInterrupts and the
// processor-mode functions next to it in the ROM: returns the CPSR's IRQ-disable
// bit (0x80), the bit those functions toggle. A bare register read, so there is
// no C form to lose.

asm unsigned int OS_GetCpsrIrq(void) { mrs r0, cpsr; and r0, r0, #0x80; bx lr }

// Cross-matched from sm64ds-decomp (https://github.com/tangosdev/sm64ds-decomp),
// src/ARMProcessorMode.c. Compiles byte-identical here too (verified: tools/match.py
// --func ARMProcessorMode --addr 0x023320e4 --size 0xc --module unk_autoload_0
// --version dsi/1.3) - this is a compiler-runtime/SDK primitive (MSL or
// NitroSDK/TwlSDK hardware abstraction layer) statically linked unchanged
// across both projects, not game-specific code. See notes/cross-project-matching.md.

asm u32 ARMProcessorMode(void) { mrs r0, cpsr; and r0, r0, #0x1f; bx lr }

// HAND-ASM PRIMITIVE: register-only busy-wait spin loop (cycle-count delay,
// likely a NitroSDK/TwlSDK-style OS_SpinWait) - no separate C shape to lose.
// A plain-C do-while translation of this either optimizes away entirely
// (verified: `count` has no observable effect, non-volatile compiles to a
// bare `bx lr`) or, if `volatile` is added to survive that, forces per-
// iteration stack loads/stores that don't match the real 3-instruction body
// at all. The tight loop directly reuses SUBS's own carry flag for the
// branch rather than a separate CMP - a hand-timed cycle-count loop, not
// something this compiler's do-while lowering produces from source.

asm void OS_SpinWaitCpuCycles(unsigned int count) {
Loop:
    subs r0, r0, #4
    bhs Loop
    bx lr
}

#pragma push
#pragma thumb on
// Busy-waits about this many system (33MHz) cycles; the CPU runs at twice
// that, and the call itself costs about 16 CPU cycles.
void OS_SpinWaitSysCycles(unsigned int cycles)
{
    unsigned int cpuCycles = cycles * 2;
    if (cpuCycles > 16)
        OS_SpinWaitCpuCycles(cpuCycles - 16);
}
#pragma pop

#pragma push
#pragma thumb on
// Sleeps until the next V-blank interrupt has been handled.
void OS_WaitVBlankIntr(void)
{
    SVC_WaitByLoop(1);
    OS_WaitIrq(1, OS_IE_V_BLANK);
}
#pragma pop
