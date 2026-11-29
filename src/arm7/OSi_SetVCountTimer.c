// decomp: module=arm7 addr=0x022c69f8 name=OSi_SetVCountTimer
// flags: -noThumb

// Installs the V-count-match IRQ handler at 0x037fe5c8, programs the 9-bit
// compare line from the caller's descriptor (+0x10) into REG_DISPSTAT's split
// LYC field (bits 15..8 plus bit 7), enables the V-count IRQ (bit 0x20) and
// unmasks IRQ source 4.
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/valarm.h"

extern void FUN_037fe5c8(void);   // OSi_VAlarmHandler (WRAM copy)

void OSi_SetVCountTimer(OSVAlarm *alarm)
{
    OS_SetIrqFunction(OS_IE_V_COUNT, FUN_037fe5c8);
    reg_GX_DISPSTAT =
        (reg_GX_DISPSTAT & 0x3f) |
        ((alarm->fire & 0xff) << 8) | ((alarm->fire & 0x100) >> 1);
    reg_GX_DISPSTAT |= REG_GX_DISPSTAT_VQI_MASK;
    OS_EnableIrqMask(OS_IE_V_COUNT);
}
