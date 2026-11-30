// decomp: module=unk_autoload_0 addr=0x02338b04 name=TPi_TPCallback
// PXI receive callback for the touch panel: stores samples the ARM7 sends
// and completes (or fails) the request named in the message.

#include "include/tp.h"
#include "include/nitro/os/system.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

// Copies the sample the ARM7 left in shared memory into a TPData.
static inline void TPi_CopyTpFromSystemWork(TPData *tp)
{
    TPiData tp_raw;

    tp_raw.halfs[0] = HW_TOUCHPANEL_BUF[0];
    tp_raw.halfs[1] = HW_TOUCHPANEL_BUF[1];
    tp->x = (u16)tp_raw.e.x;
    tp->y = (u16)tp_raw.e.y;
    tp->touch = (u8)tp_raw.e.touch;
    tp->validity = (u8)tp_raw.e.validity;
}

void TPi_TPCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    u16 result;
    u16 command;

    result = (u16)(data & SPI_PXI_DATA_MASK);
    command = (u16)((result & 0x7f00) >> 8);

    if (err) {
        G_023c3528.err_flg |= 1 << command;
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(command, TP_RESULT_PXI_BUSY, 0);
        }
        return;
    }

    if (command == SPI_PXI_COMMAND_TP_AUTO_SAMPLING) {
        G_023c3528.index++;
        if (G_023c3528.index >= G_023c3528.bufSize) {
            G_023c3528.index = 0;
        }
        TPi_CopyTpFromSystemWork(&G_023c3528.samplingBufs[G_023c3528.index]);
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(command, TP_RESULT_SUCCESS, (u8)G_023c3528.index);
        }
        return;
    }

    if (!(data & SPI_PXI_END_BIT)) {
        return;
    }

    switch ((u8)result) {
    case SPI_PXI_RESULT_SUCCESS:
        switch (command) {
        case SPI_PXI_COMMAND_TP_SAMPLING:
            TPi_CopyTpFromSystemWork(&G_023c3528.buf);
            G_023c3528.state = TP_STATE_READY;
            break;
        case SPI_PXI_COMMAND_TP_AUTO_ON:
            G_023c3528.state = TP_STATE_AUTO_SAMPLING;
            break;
        case SPI_PXI_COMMAND_TP_AUTO_OFF:
            G_023c3528.state = TP_STATE_READY;
            break;
        }
        G_023c3528.command_flg &= ~(1 << command);
        if (G_023c3528.callback != NULL) {
            G_023c3528.callback(command, TP_RESULT_SUCCESS, 0);
        }
        return;

    case SPI_PXI_RESULT_EXCLUSIVE:
        result = TP_RESULT_EXCLUSIVE;
        break;
    case SPI_PXI_RESULT_INVALID_PARAMETER:
        result = TP_RESULT_INVALID_PARAMETER;
        break;
    case SPI_PXI_RESULT_ILLEGAL_STATUS:
        result = TP_RESULT_ILLEGAL_STATUS;
        break;

    case SPI_PXI_RESULT_INVALID_COMMAND:
    default:
        goto fatal;
    }

    G_023c3528.err_flg |= 1 << command;
    G_023c3528.command_flg &= ~(1 << command);
    if (G_023c3528.callback != NULL) {
        G_023c3528.callback(command, (u8)result, 0);
    }
    return;

fatal:
    // The ARM7 did not recognise the command: nothing sane to report.
    OSi_TerminateAfterExitHook();
}
