// decomp: module=unk_autoload_0 addr=0x023326f0 name=CARD_TerminateForPulledOut
#include "include/nds/types.h"

#define PM_RESULT_SUCCESS 0
#define PM_RESULT_BUSY 4

// Set by the launcher when the system should power off once the card is pulled.
#define OS_SHUTDOWN_FLAG (*(volatile u16 *)0x02ffffa8)

u32 PM_ForceToPowerOff(void);            // asks the ARM7 to power off (PM_ForceToPowerOff)
void OS_SpinWaitSysCycles(u32 cycles);
void CARDi_SendPxiWord(u32 data, s32 retryWait);
void MI_StopAllDma(void);
void OSi_TerminateAfterExitHook(void);

// Card pulled out: power off if possible, otherwise stop the program.
void CARD_TerminateForPulledOut(void)
{
    int fallback = 1;

    if ((OS_SHUTDOWN_FLAG & 0x8000) >> 15) {
        u32 result = PM_ForceToPowerOff();
        while (result == PM_RESULT_BUSY) {
            OS_SpinWaitSysCycles(0x51d23);
            result = PM_ForceToPowerOff();
        }
        if (result == PM_RESULT_SUCCESS)
            fallback = 0;
    }
    if (fallback)
        CARDi_SendPxiWord(1, 1);    // tell the ARM7 to stop instead
    MI_StopAllDma();
    OSi_TerminateAfterExitHook();
}
