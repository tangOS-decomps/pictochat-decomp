// decomp: module=arm7 addr=0x022c0b24 name=Main_RomLoadThread
// flags: -O4,s

// Copy thread started by NitroSpMain. On request it first reads the 3-byte
// length word, then copies romSize bytes from the card in 0x2000-byte chunks
// under the card lock, sleeping two ticks between chunks.

#pragma thumb on
#include "include/sp_main.h"
extern void FUN_022ca1b4(int lockId);
extern void FUN_022ca1fc(int lockId);
extern void FUN_022cafd8(unsigned int src, unsigned int len, void *dst);
extern void FUN_022c0bb0(int ticks);
extern void FUN_022c0bbc(void *queue);
void Main_RomLoadThread(void *arg)
{
    int left;
    int chunk;
    for (;;) {
        if (SP_MAIN_WORK->romPending != 0) {
            SP_MAIN_WORK->romSize = 0;
            FUN_022ca1b4(SP_MAIN_WORK->cardLockId);
            FUN_022cafd8(SP_MAIN_WORK->romSrc, 3, &SP_MAIN_WORK->romSize);
            FUN_022ca1fc(SP_MAIN_WORK->cardLockId);
            SP_MAIN_WORK->romSize >>= 2;
            if (SP_MAIN_WORK->romSize > SP_MAIN_WORK->romSizeMax)
                for (;;) {
                }
        }
        left = SP_MAIN_WORK->romSize;
        for (;;) {
            chunk = 0x2000;
            if (left < 0x2000)
                chunk = left;
            FUN_022ca1b4(SP_MAIN_WORK->cardLockId);
            FUN_022cafd8(SP_MAIN_WORK->romSrc, chunk, (void *)SP_MAIN_WORK->romDest);
            FUN_022ca1fc(SP_MAIN_WORK->cardLockId);
            SP_MAIN_WORK->romSrc += chunk;
            SP_MAIN_WORK->romDest += chunk;
            left -= chunk;
            if (left == 0)
                break;
            FUN_022c0bb0(2);
        }
        SP_MAIN_WORK->busy = 0;
        FUN_022c0bbc(0);
    }
}
