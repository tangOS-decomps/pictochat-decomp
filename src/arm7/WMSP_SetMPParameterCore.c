// decomp: module=arm7 addr=0x022d6470 name=WMSP_SetMPParameterCore
// flags: -O4,s -noThumb

// Applies the fields of an MP parameter block that its mask selects and
// returns the result code. Fields that must be set before MP starts are
// dropped while MP is running. oldParam, when given, receives every field.
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct WMMPParam {
    u32 mask;                       /* 0x00 */
    u16 minFrequency;               /* 0x04 */
    u16 frequency;                  /* 0x06 */
    u16 maxFrequency;               /* 0x08 */
    u16 parentSize;                 /* 0x0a */
    u16 childSize;                  /* 0x0c */
    u16 parentInterval;             /* 0x0e */
    u16 childInterval;              /* 0x10 */
    u16 parentVCount;               /* 0x12 */
    u16 childVCount;                /* 0x14 */
    u16 defaultRetryCount;          /* 0x16 */
    u8 minPollBmpMode;              /* 0x18 */
    u8 singlePacketMode;            /* 0x19 */
    u8 ignoreFatalErrorMode;        /* 0x1a */
    u8 ignoreSizePrecheckMode;      /* 0x1b */
} WMMPParam;

typedef struct WMSPStatus {
    u16 state;                      /* 0x000 */
    u8 pad002[0x30 - 0x2];
    u16 mpParentSize;               /* 0x030 */
    u16 mpChildSize;                /* 0x032 */
    u16 mpParentMaxSize;            /* 0x034 */
    u8 pad036[0x40 - 0x36];
    u16 mpParentVCount;             /* 0x040 */
    u16 mpChildVCount;              /* 0x042 */
    u16 mpParentInterval;           /* 0x044 */
    u16 mpChildInterval;            /* 0x046 */
    u64 mpParentIntervalTick;       /* 0x048 */
    u64 mpChildIntervalTick;        /* 0x050 */
    u16 mpMinFreq;                  /* 0x058 */
    u16 mpFreq;                     /* 0x05a */
    u16 mpMaxFreq;                  /* 0x05c */
    u8 pad05e[0x62 - 0x5e];
    s16 mpCount;                    /* 0x062 */
    u8 pad064[0x92 - 0x64];
    u16 mpMinPollBmpMode;           /* 0x092 */
    u16 mpSinglePacketMode;         /* 0x094 */
    u8 pad096[0x98 - 0x96];
    u16 mpDefaultRetryCount;        /* 0x098 */
    u16 mpIgnoreFatalErrorMode;     /* 0x09a */
    u16 mpIgnoreSizePrecheckMode;   /* 0x09c */
    u8 pad09e[0x7c0 - 0x9e];
    u16 mpCurrentMinFreq;           /* 0x7c0 */
    u16 mpCurrentFreq;              /* 0x7c2 */
    u16 mpCurrentMaxFreq;           /* 0x7c4 */
    u8 pad7c6[0x7ca - 0x7c6];
    u16 mpCurrentDefaultRetryCount; /* 0x7ca */
    u16 mpCurrentIgnoreFatalErrorMode; /* 0x7cc */
} WMSPStatus;

typedef struct WMSPWork {
    u8 pad000[0x550];
    WMSPStatus *status;             /* 0x550 */
} WMSPWork;

#define WM_MP_PARAM_MIN_FREQUENCY       0x0001
#define WM_MP_PARAM_FREQUENCY           0x0002
#define WM_MP_PARAM_MAX_FREQUENCY       0x0004
#define WM_MP_PARAM_PARENT_SIZE         0x0008
#define WM_MP_PARAM_CHILD_SIZE          0x0010
#define WM_MP_PARAM_PARENT_INTERVAL     0x0020
#define WM_MP_PARAM_CHILD_INTERVAL      0x0040
#define WM_MP_PARAM_PARENT_VCOUNT       0x0080
#define WM_MP_PARAM_CHILD_VCOUNT        0x0100
#define WM_MP_PARAM_DEFAULT_RETRY_COUNT 0x0200
#define WM_MP_PARAM_MIN_POLL_BMP_MODE   0x0400
#define WM_MP_PARAM_SINGLE_PACKET_MODE  0x0800
#define WM_MP_PARAM_IGNORE_FATAL_ERROR_MODE 0x1000
#define WM_MP_PARAM_IGNORE_SIZE_PRECHECK_MODE 0x2000
#define WM_MP_PARAM_MASK                0x3fff
#define WM_MP_PARAM_MUST_SET_BEFORE_MP  0x2c00

#define NULL ((void *)0)

#define WM_STATE_MP_PARENT  9
#define WM_STATE_MP_CHILD   10

#define WM_ERRCODE_SUCCESS          0
#define WM_ERRCODE_ILLEGAL_STATE    3
#define WM_ERRCODE_INVALID_PARAM    6

extern WMSPWork G_023190dc;

extern int FUN_037cb520(void);
extern void FUN_037cb534(int enabled);
extern void FUN_022ce858(u16 size);
extern void FUN_022ce884(u16 size);

/*
 * Microseconds to /64 timer ticks, with /1024 standing in for /1000. With
 * propagation off the multiplier stays a 32-bit value and the product is a
 * single umull, as in the ROM.
 */
#pragma opt_propagation off
static u64 WMSP_MicroSecondsToTicks(u16 us)
{
    u32 mul = 33514;
    return (u64)us * mul / 64 / 1024;
}

/* VCount lines 191-219 are off limits for MP; anything past 262 does not exist. */
#define WMSP_IsValidVCount(vcount) ((vcount) <= 190 || ((vcount) >= 220 && (vcount) <= 262))

u16 WMSP_SetMPParameterCore(const WMMPParam *param, WMMPParam *oldParam)
{
    u16 value;
    int enabled;
    u16 result;
    u32 mask;
    WMSPStatus *status;

    status = G_023190dc.status;
    mask = param->mask;
    result = WM_ERRCODE_SUCCESS;

    if (status->state == WM_STATE_MP_PARENT || status->state == WM_STATE_MP_CHILD) {
        if (mask & WM_MP_PARAM_MUST_SET_BEFORE_MP) {
            mask &= ~WM_MP_PARAM_MUST_SET_BEFORE_MP;
            result = WM_ERRCODE_ILLEGAL_STATE;
        }
    }

    enabled = FUN_037cb520();

    if (oldParam != NULL) {
        oldParam->mask = WM_MP_PARAM_MASK;
        oldParam->minFrequency = status->mpMinFreq;
        oldParam->frequency = status->mpFreq;
        oldParam->maxFrequency = status->mpMaxFreq;
        oldParam->parentSize = status->mpParentSize;
        oldParam->childSize = status->mpChildSize;
        oldParam->parentInterval = status->mpParentInterval;
        oldParam->childInterval = status->mpChildInterval;
        oldParam->parentVCount = status->mpParentVCount;
        oldParam->childVCount = status->mpChildVCount;
        oldParam->defaultRetryCount = status->mpDefaultRetryCount;
        oldParam->minPollBmpMode = status->mpMinPollBmpMode;
        oldParam->singlePacketMode = status->mpSinglePacketMode;
        oldParam->ignoreFatalErrorMode = status->mpIgnoreFatalErrorMode;
        oldParam->ignoreSizePrecheckMode = status->mpIgnoreSizePrecheckMode;
    }

    if (mask & WM_MP_PARAM_MIN_FREQUENCY) {
        value = param->minFrequency;
        if (value == 0) {
            value = 16;
        }
        status->mpMinFreq = value;
        status->mpCurrentMinFreq = value;
    }
    if (mask & WM_MP_PARAM_FREQUENCY) {
        value = param->frequency;
        if (value == 0) {
            value = 16;
        }
        status->mpFreq = value;
        status->mpCurrentFreq = value;
        if (status->mpCount > value) {
            status->mpCount = value;
        }
    }
    if (mask & WM_MP_PARAM_MAX_FREQUENCY) {
        value = param->maxFrequency;
        if (value == 0) {
            value = 16;
        }
        status->mpMaxFreq = value;
        status->mpCurrentMaxFreq = value;
        if (status->mpCount > value) {
            status->mpCount = value;
        }
    }
    if (mask & WM_MP_PARAM_PARENT_SIZE) {
        if (status->mpParentMaxSize < (u16)((param->parentSize + 1) & ~1)) {
            result = WM_ERRCODE_INVALID_PARAM;
        } else {
            FUN_022ce858(param->parentSize);
        }
    }
    if (mask & WM_MP_PARAM_CHILD_SIZE) {
        if ((u16)((param->childSize + 1) & ~1) > 0x200) {
            result = WM_ERRCODE_INVALID_PARAM;
        } else {
            FUN_022ce884(param->childSize);
        }
    }
    if (mask & WM_MP_PARAM_PARENT_INTERVAL) {
        value = param->parentInterval;
        if (value > 10000) {
            result = WM_ERRCODE_INVALID_PARAM;
        } else {
            status->mpParentInterval = value;
            status->mpParentIntervalTick = WMSP_MicroSecondsToTicks(value);
        }
    }
    if (mask & WM_MP_PARAM_CHILD_INTERVAL) {
        value = param->childInterval;
        if (value > 10000) {
            result = WM_ERRCODE_INVALID_PARAM;
        } else {
            status->mpChildInterval = value;
            status->mpChildIntervalTick = WMSP_MicroSecondsToTicks(value);
        }
    }
    if (mask & WM_MP_PARAM_PARENT_VCOUNT) {
        value = param->parentVCount;
        if (WMSP_IsValidVCount(value)) {
            status->mpParentVCount = value;
        } else {
            result = WM_ERRCODE_INVALID_PARAM;
        }
    }
    if (mask & WM_MP_PARAM_CHILD_VCOUNT) {
        value = param->childVCount;
        if (WMSP_IsValidVCount(value)) {
            status->mpChildVCount = value;
        } else {
            result = WM_ERRCODE_INVALID_PARAM;
        }
    }
    if (mask & WM_MP_PARAM_DEFAULT_RETRY_COUNT) {
        status->mpCurrentDefaultRetryCount = status->mpDefaultRetryCount = param->defaultRetryCount;
    }
    if (mask & WM_MP_PARAM_MIN_POLL_BMP_MODE) {
        status->mpMinPollBmpMode = param->minPollBmpMode;
    }
    if (mask & WM_MP_PARAM_SINGLE_PACKET_MODE) {
        status->mpSinglePacketMode = param->singlePacketMode;
    }
    if (mask & WM_MP_PARAM_IGNORE_FATAL_ERROR_MODE) {
        status->mpIgnoreFatalErrorMode = param->ignoreFatalErrorMode;
        status->mpCurrentIgnoreFatalErrorMode = status->mpIgnoreFatalErrorMode;
    }
    if (mask & WM_MP_PARAM_IGNORE_SIZE_PRECHECK_MODE) {
        status->mpIgnoreSizePrecheckMode = param->ignoreSizePrecheckMode;
    }

    FUN_037cb534(enabled);
    return result;
}
