// decomp: module=arm7 addr=0x022ce324 name=WlBeacon_SetGameInfo
// flags: -O4,s -noThumb

/* Parent settings as the ARM9 hands them over (WMParentParam layout). */
typedef struct WlParentParam {
    void *userGameInfo;             /* +0x00 */
    unsigned short userGameInfoLength; /* +0x04 */
    unsigned short padding;
    unsigned int ggid;              /* +0x08 */
    unsigned short tgid;            /* +0x0c */
    unsigned short entryFlag;       /* +0x0e */
    unsigned short maxEntry;        /* +0x10 */
    unsigned short multiBootFlag;   /* +0x12 */
    unsigned short KS_Flag;         /* +0x14 */
    unsigned short CS_Flag;         /* +0x16 */
    unsigned char unk18[0x1c];
    unsigned short parentMaxSize;   /* +0x34 */
    unsigned short childMaxSize;    /* +0x36 */
} WlParentParam;

/* Game info carried in the beacon (WMGameInfo layout). */
typedef struct WlGameInfo {
    unsigned short magicNumber;     /* +0x00 */
    unsigned char ver;              /* +0x02 */
    unsigned char platform;         /* +0x03 */
    unsigned int ggid;              /* +0x04 */
    unsigned short tgid;            /* +0x08 */
    unsigned char userGameInfoLength; /* +0x0a */
    unsigned char attribute;        /* +0x0b */
    unsigned short parentMaxSize;   /* +0x0c */
    unsigned short childMaxSize;    /* +0x0e */
    unsigned short userGameInfo[56]; /* +0x10 */
} WlGameInfo;

#define WM_ATTR_FLAG_ENTRY  1
#define WM_ATTR_FLAG_MB     2
#define WM_ATTR_FLAG_KS     4

extern void FUN_037cb8b4(const void *src, void *dst, unsigned int size);

void WlBeacon_SetGameInfo(WlGameInfo *info, const WlParentParam *param)
{
    info->ggid = param->ggid;
    info->tgid = param->tgid;
    info->attribute = (unsigned char)((param->entryFlag ? WM_ATTR_FLAG_ENTRY : 0)
                                    | (param->multiBootFlag ? WM_ATTR_FLAG_MB : 0)
                                    | (param->KS_Flag ? WM_ATTR_FLAG_KS : 0));
    info->userGameInfoLength = (unsigned char)param->userGameInfoLength;
    info->magicNumber = 1;
    info->ver = 1;
    info->platform = 0;
    info->parentMaxSize = param->parentMaxSize;
    /* A multiboot parent caps each child's payload at 8 bytes. */
    info->childMaxSize = (param->multiBootFlag && param->childMaxSize >= 8) ? 8 : param->childMaxSize;
    if (info->userGameInfoLength != 0) {
        FUN_037cb8b4(param->userGameInfo, info->userGameInfo,
                     (info->userGameInfoLength + 1) & ~1);
    }
}
