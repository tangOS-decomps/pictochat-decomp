// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/os_wram_arm7.h"

// size: 0x68 - includes the trailing pool word.

// Streams 0x69 entries out to the codec: for each index i, reads register
// 0x64+i into a scratch word and hands it to WlHw_WriteBb, then issues the
// final 0x5a/2 command.
//
// WlHw_WriteBb's own definition takes unsigned short parameters, but this call
// site passes the scratch word straight through (`ldr r1,[sp]` with no
// narrowing), so the extern is declared with int parameters here - a u16
// parameter makes mwcc insert the lsl/lsr pair the ROM does not have.

extern void WlWork_ReadFirmwareData(int index, int n, void *dst);
extern unsigned int WlHw_WriteBb(int cmd, int data);

void WlHw_InitBbFromFirmware(void)
{
    int buf;
    unsigned int i;
    int reg;

    *(volatile unsigned short *)0x04808160 = 0x100;
    buf = 0;
    reg = 0x64;
    for (i = 0; i < 0x69; i++) {
        WlWork_ReadFirmwareData(reg, 1, (unsigned char *)&buf);
        WlHw_WriteBb(i, buf);
        reg++;
    }
    WlHw_WriteBb(0x5a, 2);
}

//
// Wireless init from the firmware header: 16 W registers from firmware 0x44
// (offsets in G_02316418), then the RF chip entries from 0xce. Type 3 chips
// take one byte per entry plus an index; the others take (bits + 7) / 8 bytes
// per entry, and type 2 keeps the entry whose top bits are 9.

#define REG_W_RF_CNT (*(volatile unsigned short *)0x04808184)
#define W_REG(offset) (*(volatile unsigned short *)(0x04808000 + (offset)))

extern const unsigned short G_02316418[16];
extern void WlWork_ReadFirmwareData(int offset, int length, void *dst);
extern void WlHw_WriteRf(unsigned int value);

void WlHw_InitFromFirmware(void)
{
    unsigned int i;
    int offset;
    unsigned int count;
    int bytes;
    WlFwRfInfo *rf = &WL_WORK->rf;
    unsigned int data;
    unsigned int value = 0;

    for (i = 0; i < 16; i++) {
        WlWork_ReadFirmwareData(0x44 + i * 2, 2, &value);
        W_REG(G_02316418[i]) = value;
    }

    data = ((unsigned int)rf->rfBits >> 7) << 8;
    data = (rf->rfBits & 0x7f) | data;
    REG_W_RF_CNT = data;
    offset = 0xce;
    bytes = ((rf->rfBits & 0x7f) + 7) / 8;
    count = rf->rfCount;

    if (rf->rfType == 3) {
        WlWork_ReadFirmwareData(0xce + count, 1, &rf->rfExtra);
        for (i = 0; i < count; i++, offset++) {
            data = 0;
            WlWork_ReadFirmwareData(offset, 1, &data);
            data |= (i << 8) + 0x50000;
            WlHw_WriteRf(data);
        }
    } else {
        data = 0;
        while (count != 0) {
            WlWork_ReadFirmwareData(offset, bytes, &data);
            WlHw_WriteRf(data);
            count--;
            offset += bytes;
            if (rf->rfType == 2 && (data >> 18) == 9) {
                rf->rfSaved = data & ~0x7c00;
            }
        }
    }
}

// Sets up the three OS alarms of the ARM7 state block (+0x608, +0x634 and
// +0x660, 0x2c bytes each). If the OS alarm system is not running yet it only
// latches error bit 6 in the status halfword at +0x33e.

void WlWork_CreateAlarms(void)
{
    int base = *(int *)0x0380fff4;

    if (FUN_037cabb0() == 0) {
        *(unsigned short *)(base + 0x33e) |= 0x40;
    } else {
        FUN_037cabc0((void *)(base + 0x608));
        FUN_037cabc0((void *)(base + 0x634));
        FUN_037cabc0((void *)(base + 0x660));
    }
}

// Clears the word it is given. Nothing in arm7 calls it directly.

void FUN_022d89d8(int *p)
{
    *p = 0;
}

// Waits `usec` microseconds through WlAlarm_WaitUsec (0x037fb664) with the
// handler at 0x0230bc88; the radio bring-up code calls it with 5000 and 1500
// between register writes.
void WlHw_Wait(u32 usec)
{
    FUN_037fb664(usec, FUN_0230bc88);
}

#pragma push
// Restarts the periodic alarm (WL_WORK->alarm[0]): cancels it, then fires `handler`
// every `ms` milliseconds starting one period from now.

// Milliseconds to timer ticks: the DS system clock divided by the /64
// prescaler is 0x82ea/64 ticks per millisecond.
#define TICKS_PER_MSEC_NUM 0x82ea

#pragma opt_propagation off

void WlWork_SetPeriodicAlarm(unsigned int ms, OSAlarmHandler handler)
{
    unsigned int mul;
    unsigned int period;
    OSTick start;

    FUN_037cade0(&WL_WORK->alarm[0]);
    mul = TICKS_PER_MSEC_NUM;
    period = ((unsigned long long)ms * mul) >> 6;
    start = FUN_037caa3c() + period;
    FUN_037cad6c(&WL_WORK->alarm[0], start, period, handler, NULL);
}
#pragma pop

// Cancels the periodic alarm (WL_WORK->alarm[0], see WlWork_SetPeriodicAlarm)
// through OS_CancelAlarm's WRAM address.

void WlWork_StopPeriodicAlarm(void)
{
    FUN_037fe090(&WL_WORK->alarm[0]);
}

/// Timer tick work (no direct caller in arm7; most likely the handler given
// to WlWork_SetPeriodicAlarm): counts the tick at +0x3ec and queues the
// routine tasks (1,0xa), (2,0x12) and (1,0x11), plus (2,0x13) while +0x1fc is
// set and (2,0x15) while +0x3f4 is set.

typedef struct WlTickWork {
    unsigned char pad000[0x1fc];
    unsigned short flag1fc;         /* +0x1fc */
    unsigned char pad1fe[0x3ec - 0x1fe];
    int tickCount;                  /* +0x3ec */
    unsigned char pad3f0[0x3f4 - 0x3f0];
    unsigned short flag3f4;         /* +0x3f4 */
} WlTickWork;

void WlWork_PeriodicTick(void)
{
    WlTickWork *w = *(WlTickWork **)0x0380fff4;

    w->tickCount++;
    FUN_037c5628(1, 0xa);
    FUN_037c5628(2, 0x12);
    FUN_037c5628(1, 0x11);
    if (w->flag1fc != 0) {
        FUN_037c5628(2, 0x13);
    }
    if (w->flag3f4 != 0) {
        FUN_037c5628(2, 0x15);
    }
}

#pragma push
// Restarts the shared alarm (WL_WORK->alarm[1]): cancels whatever was pending and re-arms it for
// the given delay, converted from milliseconds to ticks, with the supplied
// handler and a null user argument.

// Milliseconds to timer ticks: the DS system clock divided by the /64
// prescaler is 0x82ea/64 ticks per millisecond.

#pragma opt_propagation off

void WlWork_SetAlarm(unsigned int ms, OSAlarmHandler handler) {
    unsigned int mul;
    FUN_037cade0(&WL_WORK->alarm[1]);
    mul = TICKS_PER_MSEC_NUM;
    FUN_037cacfc(&WL_WORK->alarm[1],
                 ((unsigned long long)ms * mul) >> 6, handler, NULL);
}
#pragma pop

// NOTE: verify with --size 0x20, not the batch's 0x18 - the ROM's own 2
// trailing literal-pool words (the WL work pointer, the tail-call target) sit
// right after `bx ip` and are part of the function's true byte range (same
// excluded-pool-word issue as OSi_SetTimerReserved/WlHw_WriteRf).

// Cancels WL_WORK->alarm[1], the one WlAlarm_WaitUsec waits on.
void FUN_022d8bfc(void)
{
    FUN_037fe090(&WL_WORK->alarm[1]);
}

//
// Copies a halfword-rounded block out of the MAC RX ring in W RAM, wrapping
// at 0x04805f60 back by the ring size kept at work+0x3de.

#define W_RXBUF_END 0x04805f60

void WlHw_ReadRxBuf(void *dst, unsigned int src, unsigned int length)
{
    unsigned int first;
    unsigned int rest;

    length = (length + 1) & ~1;
    if (src + length > W_RXBUF_END) {
        first = W_RXBUF_END - src;
        rest = length - first;
    } else {
        first = length;
        rest = 0;
    }
    FUN_037cb78c((const void *)src, dst, first);
    if (rest != 0) {
        FUN_037cb78c((const void *)(src + first - WL_WORK->mac.rxBufLen), (unsigned char *)dst + first, rest);
    }
}
