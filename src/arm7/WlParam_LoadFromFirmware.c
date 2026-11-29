// decomp: module=arm7 addr=0x022d77ec name=WlParam_LoadFromFirmware
// flags: -O4,s -noThumb
// NOTE: verify with --size 0x150, not the nominal 0x134 - the stated size
// excludes this function's own trailing 7-word literal pool.
//
// One-shot configuration of the wireless MAC from the flash calibration data:
// pulls the 6-byte station address (record 0x36) and the enabled-channel mask
// (record 0x3c) out of the config block, then walks the whole register-setter
// table putting every tunable back to its power-on default. Finishes by
// seeding the random/backoff state from three reads of 0x04808044 and marking
// the state block as configured.

extern void WlWork_ReadFirmwareData(int record, int len, void *out);
extern void WlParam_SetMacAddress(void *addr);
extern void WlParam_SetRetryLimit(int v);
extern void WlParam_SetEnableChannel(unsigned short channels);
extern void WlHw_SetMacMode(int v);
extern void WlParam_SetRate(int v);
extern void WlParam_SetWepMode(int v);
extern void WlParam_SetWepKeyId(int v);
extern void WlParam_SetWepKey(void *p);
extern void WlParam_SetBeaconPeriod(int v);
extern void WlParam_SetBeaconType(int v);
extern void WlParam_SetResBcSsid(int v);
extern void WlParam_SetBeaconLostTh(int v);
extern void WlParam_SetActiveZone(int a, int b);
extern void WlParam_SetSsidMask(void *p);
extern void WlParam_SetPreambleType(int v);
extern void WlParam_SetAuthAlgo(int v);
extern void WlParam_SetRateSet(void *p);
extern void WlParam_SetCcaModeEdTh(int a, int b);
extern void WlParam_SetLifeTime(int v);
extern void WlParam_SetDiversity(int a, int b);
extern void WlParam_SetMainAntenna(int v);
extern void WlParam_SetBeaconSendRecvInd(int v);
extern void WlParam_SetNullKeyResMode(int v);
extern void FUN_022d8d88(int seed, int extra);

void WlParam_LoadFromFirmware(void)
{
    unsigned short channels;
    unsigned char addr[6];
    unsigned short lo;
    unsigned short hi;
    unsigned short rest;

    WlWork_ReadFirmwareData(0x36, 6, addr);
    WlWork_ReadFirmwareData(0x3c, 2, &channels);

    WlParam_SetMacAddress(addr);
    WlParam_SetRetryLimit(7);
    WlParam_SetEnableChannel((unsigned short)(channels & 0x7ffe));
    WlHw_SetMacMode(2);
    WlParam_SetRate(0);
    WlParam_SetWepMode(0);
    WlParam_SetWepKeyId(0);
    WlParam_SetWepKey((void *)0x02316438);
    WlParam_SetBeaconPeriod(0x1f4);
    WlParam_SetBeaconType(0);
    WlParam_SetResBcSsid(0);
    WlParam_SetBeaconLostTh(0x10);
    WlParam_SetActiveZone(0xffff, 0);
    WlParam_SetSsidMask((void *)0x023163d8);
    WlParam_SetPreambleType(1);
    WlParam_SetAuthAlgo(0);
    WlParam_SetRateSet((void *)0x023163d4);
    WlParam_SetCcaModeEdTh(0, 0x1f);
    WlParam_SetLifeTime(5);
    WlParam_SetDiversity(0, 0);
    WlParam_SetMainAntenna(0);
    WlParam_SetBeaconSendRecvInd(0);
    WlParam_SetNullKeyResMode(0);

    lo = *(volatile unsigned short *)0x04808044;
    hi = *(volatile unsigned short *)0x04808044;
    rest = *(volatile unsigned short *)0x04808044;
    FUN_022d8d88(lo + (hi << 8), rest);

    *(unsigned short *)(*(unsigned char **)0x0380fff4 + 0x358) = 1;
}
