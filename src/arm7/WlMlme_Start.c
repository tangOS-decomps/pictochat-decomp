// decomp: module=arm7 addr=0x022dafac name=WlMlme_Start
// flags: -O4,s -noThumb
//
// MLME start request: begins a BSS as parent. Valid in modes 0 and 1 with all
// 0x20 buffers free. Checks the SSID length (1..32), beacon period (10..1000),
// DTIM period (1..255), channel, both rate sets and the game info length, and
// that the configuration CRC is good (error 0xe otherwise), then programs
// everything through the WlParam setters. Mode 0 uses the fixed BSSID at
// 0x023165dc, mode 1 the station's own MAC address.
#include "include/os_wram_arm7.h"

typedef struct Req {
    char pad0[0x10];
    unsigned short ssidLength;      /* +0x10 */
    unsigned char ssid[0x20];       /* +0x12 */
    unsigned short beaconPeriod;    /* +0x32 */
    unsigned short dtimPeriod;      /* +0x34 */
    unsigned short channel;         /* +0x36 */
    unsigned short basicRateSet;    /* +0x38 */
    unsigned short supportRateSet;  /* +0x3a */
    unsigned short gameInfoLength;  /* +0x3c */
    unsigned char gameInfo[0x80];   /* +0x3e */
} Req;

typedef struct Rep {
    char pad0[2];
    unsigned short length;          /* +0x02 */
} Rep;

typedef struct Config {
    void *stations;                 /* +0x31c */
    char pad4[4];
    unsigned short macAdrs[3];      /* +0x324 */
    char pade[0x12 - 0xe];
    unsigned short mode;            /* +0x32e */
} Config;

typedef struct Param {
    char pad0[8];
    unsigned short bufAvail;        /* +0x34c */
    char pada[0xa4 - 0xa];
    unsigned short gameInfoUpdated; /* +0x3e8 */
} Param;

typedef struct Base {
    char pad000[0x31c];
    Config config;                  /* +0x31c */
    char pad330[0x344 - 0x330];
    Param param;                    /* +0x344 */
} Base;

extern unsigned short G_023165dc[];
extern unsigned int WlParam_IsChannelEnabled(unsigned int channel);
extern int WlWork_CheckConfigCrc(int arg);
extern int WlParam_SetBssid(unsigned short *bssid);
extern int WlParam_SetSsid(unsigned int len, unsigned char *ssid);
extern int WlParam_SetBeaconPeriod(unsigned short period);
extern int WlParam_SetDtimPeriod(unsigned short period);
extern int WlHw_SetChannel(unsigned short channel, int fromCache);
extern int WlParam_SetRateSet(unsigned short *rateSet);
extern int WlParam_SetGameInfo(unsigned short length, const void *data);

int WlMlme_Start(Req *req, Rep *rep)
{
    Base *g = *(Base **)0x0380fff4;
    Param *param = &g->param;
    Config *config = &g->config;

    rep->length = 1;
    if (config->mode != 1 && config->mode != 0) {
        return 0xb;
    }
    if (param->bufAvail != 0x20) {
        return 1;
    }
    if (req->ssidLength > 0x20) {
        return 5;
    }
    if (req->ssidLength == 0) {
        return 5;
    }
    if (req->beaconPeriod < 10) {
        return 5;
    }
    if (req->beaconPeriod > 1000) {
        return 5;
    }
    if (req->dtimPeriod == 0) {
        return 5;
    }
    if (req->dtimPeriod > 0xff) {
        return 5;
    }
    if (req->channel & 0xfff0) {
        return 5;
    }
    if (!WlParam_IsChannelEnabled(req->channel)) {
        return 5;
    }
    if (req->basicRateSet == 0) {
        return 5;
    }
    if (req->basicRateSet & ~0xfff) {
        return 5;
    }
    if (req->supportRateSet == 0) {
        return 5;
    }
    if (req->supportRateSet & ~0xfff) {
        return 5;
    }
    if (req->gameInfoLength > 0x80) {
        return 5;
    }
    if (WlWork_CheckConfigCrc(0) != 0) {
        return 0xe;
    }

    if (config->mode == 0) {
        WlParam_SetBssid(G_023165dc);
    } else {
        WlParam_SetBssid(config->macAdrs);
    }
    WlParam_SetSsid(req->ssidLength, req->ssid);
    WlParam_SetBeaconPeriod(req->beaconPeriod);
    WlParam_SetDtimPeriod(req->dtimPeriod);
    WlHw_SetChannel(req->channel, 0);
    WlParam_SetRateSet(&req->basicRateSet);
    WlParam_SetGameInfo(req->gameInfoLength, req->gameInfo);
    param->gameInfoUpdated = 0;
    FUN_037c5e70();
    return 0;
}
