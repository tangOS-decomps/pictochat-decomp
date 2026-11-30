// flags: -O4,p -noThumb
#include "include/os_wram_arm7.h"
#include "include/wl_work_arm7.h"

// Writes a command word with bit 13/14 set to the SPI-ish register at 0x04808158,
// runs the external transfer at 0x037c849c, and returns the reply from 0x0480815c.

unsigned short WlHw_ReadBb(unsigned short v)
{
    *(volatile unsigned short *)0x04808158 = v | 0x6000;
    FUN_037c849c();
    return *(volatile unsigned short *)0x0480815c;
}

// Writes a WiFi command/data register pair. The halfword at 0x0480815a is
// stored first, so that address is the pool constant and the command register
// at 0x04808158 is reached with the [r2,#-2] displacement.
// The result type must be UNSIGNED: for a signed `int` mwcc lowers the
// `cond ? -1 : 0` select to movne #1 / moveq #0 / rsb (one word too long);
// with an unsigned result it emits the mvnne #0 / moveq #0 pair the ROM has.

unsigned int WlHw_WriteBb(unsigned short cmd, unsigned short data) {
    *(volatile unsigned short *)0x0480815a = data;
    *(volatile unsigned short *)0x04808158 = cmd | 0x5000;
    if (FUN_037c849c() != 0) {
        return 0xffffffffU;
    }
    return 0;
}

// NOTE: verify with --size 0x20, not the batch's 0x18 - the ROM's own 2
// trailing literal-pool words (reg pointer, tail-call target) sit right
// after `bx ip` and are part of the function's true byte range (same
// excluded-pool-word issue as OSi_SetTimerReserved/SND_CalcRandom/SND_SetPlayerLocalVariable).

void WlHw_WriteRf(unsigned int value)
{
    *(volatile unsigned short *)0x0480817E = (unsigned short)value;
    *(volatile unsigned short *)0x0480817C = (unsigned short)(value >> 16);
    FUN_037fb780();
}

extern void WlWork_ReadFirmwareData(int index, int count, void *buf);
extern int WlMem_UpdateCrc16(unsigned int byte, int acc);

int WlHw_CalcBbConfigCrc(void)
{
    unsigned int buf;
    int n;
    unsigned int i;
    int acc;

    acc = 0;
    buf = 0;
    for (i = 0, n = 0x64; i < 0x69; i++, n++) {
        WlWork_ReadFirmwareData(n, 1, &buf);
        if (i == 1) {
            buf &= 0x80;
        }
        acc = WlMem_UpdateCrc16(buf & 0xff, acc);
    }
    return acc;
}

//
// Clears the 8-halfword table at work+0x5f8 and fills its first four slots
// with one firmware byte each, from offsets 0x40..0x43.

extern void WlWork_ReadFirmwareData(int offset, int length, void *dst);

void WlWork_LoadRfInfo(void)
{
    u16 *dst = &WL_WORK->rf.rfType;

    FUN_037cb774(0, dst, sizeof(WL_WORK->rf));
    WlWork_ReadFirmwareData(0x40, 1, &dst[0]);
    WlWork_ReadFirmwareData(0x41, 1, &dst[1]);
    WlWork_ReadFirmwareData(0x42, 1, &dst[2]);
    WlWork_ReadFirmwareData(0x43, 1, &dst[3]);
}

#pragma push
// Replays a 25-entry (offset, value) register script from G_02316488 into the
// DSi-only I/O block based at 0x04808000 (the wifi/SDIO window).
// The ROM re-derives base + i every iteration and keeps i as its own counter,
// so strength reduction has to be turned off (same lever as WlRssi_GetAverage).

#pragma opt_strength_reduction off

typedef struct {
    unsigned short off;
    unsigned short val;
} RegWrite;

extern const RegWrite G_02316488[];

void WlHw_InitRegisters(void)
{
    unsigned int i;
    for (i = 0; i < 0x19; i++) {
        *(volatile unsigned short *)(0x04808000 + G_02316488[i].off) = G_02316488[i].val;
    }
}
#pragma pop
