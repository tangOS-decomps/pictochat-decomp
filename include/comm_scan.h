#ifndef COMM_SCAN_H
#define COMM_SCAN_H

#include "include/comm_state.h"

/* Laid out like WMStartScanCallback. */
typedef struct {
    u16 command;
    u16 result;
    u16 unk_4;
    u16 unk_6;
    u16 state;
    u8 macAddress[6];   /* 0x0a: host that sent the beacon */
} CommScanArg;

enum {
    COMM_SCAN_STATE_START = 4,
    COMM_SCAN_STATE_FOUND = 5
};

#endif
