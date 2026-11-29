// decomp: module=arm7 addr=0x022dc0f4 name=WlParam_HandleSetAll
// flags: -O4,s -noThumb
//
// Applies a whole MAC configuration block field by field, OR-ing every
// setter's error code together. The caller's status halfword is primed with 1
// up front, which doubles as the return value when the state machine at
// +0x34c is not in state 0x10.

extern int WlParam_SetMacAddress(void *mac);
extern int WlParam_SetRetryLimit(unsigned int v);
extern int WlParam_SetEnableChannel(unsigned int v);
extern int WlHw_SetMacMode(unsigned int v);
extern int WlParam_SetRate(unsigned int v);
extern int WlParam_SetWepMode(unsigned int v);
extern int WlParam_SetWepKeyId(unsigned int v);
extern int WlParam_SetWepKey(void *p);
extern int WlParam_SetBeaconType(unsigned int v);
extern int WlParam_SetResBcSsid(unsigned int v);
extern int WlParam_SetBeaconLostTh(unsigned int v);
extern int WlParam_SetActiveZone(unsigned int v, int flag);
extern int WlParam_SetSsidMask(void *p);
extern int WlParam_SetPreambleType(unsigned int v);
extern int WlParam_SetAuthAlgo(unsigned int v);

typedef struct Cfgc0f4 {
    char pad0[0x10];
    unsigned char f10[6];
    unsigned short f16;
    unsigned short f18;
    char pad1[2];
    unsigned short f1c;
    unsigned short f1e;
    unsigned short f20;
    unsigned short f22;
    unsigned char f24[0x50];
    unsigned short f74;
    unsigned short f76;
    unsigned short f78;
    unsigned short f7a;
    unsigned char f7c[0x20];
    unsigned short f9c;
    unsigned short f9e;
} Cfgc0f4;

typedef struct Blkc0f4 {
    char pad[0x4c];
    unsigned short f4c;
} Blkc0f4;

int WlParam_HandleSetAll(Cfgc0f4 *cfg, unsigned short *status)
{
    int r;

    status[1] = 1;
    if (((Blkc0f4 *)(*(char **)0x0380fff4 + 0x300))->f4c != 0x10) {
        return 1;
    }
    r = WlParam_SetMacAddress(cfg->f10);
    r |= WlParam_SetRetryLimit(cfg->f16);
    r |= WlParam_SetEnableChannel(cfg->f18);
    r |= WlHw_SetMacMode(cfg->f1c);
    r |= WlParam_SetRate(cfg->f1e);
    r |= WlParam_SetWepMode(cfg->f20);
    r |= WlParam_SetWepKeyId(cfg->f22);
    r |= WlParam_SetWepKey(cfg->f24);
    r |= WlParam_SetBeaconType(cfg->f74);
    r |= WlParam_SetResBcSsid(cfg->f76);
    r |= WlParam_SetBeaconLostTh(cfg->f78);
    r |= WlParam_SetActiveZone(cfg->f7a, 0);
    r |= WlParam_SetSsidMask(cfg->f7c);
    r |= WlParam_SetPreambleType(cfg->f9c);
    r |= WlParam_SetAuthAlgo(cfg->f9e);
    return r;
}
