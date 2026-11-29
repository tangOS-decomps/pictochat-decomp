// decomp: module=arm7 addr=0x022d6470 name=WMSP_SetMPParameterCore
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Applies the fields of an MP parameter block that its mask selects and
// returns the result code. Fields that must be set before MP starts are
// dropped while MP is running. oldParam, when given, receives every field.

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
    WMStatus *status;

    status = wmspW.status;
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
        oldParam->minFrequency = status->mp_minFreq;
        oldParam->frequency = status->mp_freq;
        oldParam->maxFrequency = status->mp_maxFreq;
        oldParam->parentSize = status->mp_parentSize;
        oldParam->childSize = status->mp_childSize;
        oldParam->parentInterval = status->mp_parentInterval;
        oldParam->childInterval = status->mp_childInterval;
        oldParam->parentVCount = status->mp_parentVCount;
        oldParam->childVCount = status->mp_childVCount;
        oldParam->defaultRetryCount = status->mp_defaultRetryCount;
        oldParam->minPollBmpMode = status->mp_minPollBmpMode;
        oldParam->singlePacketMode = status->mp_singlePacketMode;
        oldParam->ignoreFatalErrorMode = status->mp_ignoreFatalErrorMode;
        oldParam->ignoreSizePrecheckMode = status->mp_ignoreSizePrecheckMode;
    }

    if (mask & WM_MP_PARAM_MIN_FREQUENCY) {
        value = param->minFrequency;
        if (value == 0) {
            value = 16;
        }
        status->mp_minFreq = value;
        status->mp_current_minFreq = value;
    }
    if (mask & WM_MP_PARAM_FREQUENCY) {
        value = param->frequency;
        if (value == 0) {
            value = 16;
        }
        status->mp_freq = value;
        status->mp_current_freq = value;
        if (status->mp_count > value) {
            status->mp_count = value;
        }
    }
    if (mask & WM_MP_PARAM_MAX_FREQUENCY) {
        value = param->maxFrequency;
        if (value == 0) {
            value = 16;
        }
        status->mp_maxFreq = value;
        status->mp_current_maxFreq = value;
        if (status->mp_count > value) {
            status->mp_count = value;
        }
    }
    if (mask & WM_MP_PARAM_PARENT_SIZE) {
        if (status->mp_parentMaxSize < (u16)((param->parentSize + 1) & ~1)) {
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
            status->mp_parentInterval = value;
            status->mp_parentIntervalTick = WMSP_MicroSecondsToTicks(value);
        }
    }
    if (mask & WM_MP_PARAM_CHILD_INTERVAL) {
        value = param->childInterval;
        if (value > 10000) {
            result = WM_ERRCODE_INVALID_PARAM;
        } else {
            status->mp_childInterval = value;
            status->mp_childIntervalTick = WMSP_MicroSecondsToTicks(value);
        }
    }
    if (mask & WM_MP_PARAM_PARENT_VCOUNT) {
        value = param->parentVCount;
        if (WMSP_IsValidVCount(value)) {
            status->mp_parentVCount = value;
        } else {
            result = WM_ERRCODE_INVALID_PARAM;
        }
    }
    if (mask & WM_MP_PARAM_CHILD_VCOUNT) {
        value = param->childVCount;
        if (WMSP_IsValidVCount(value)) {
            status->mp_childVCount = value;
        } else {
            result = WM_ERRCODE_INVALID_PARAM;
        }
    }
    if (mask & WM_MP_PARAM_DEFAULT_RETRY_COUNT) {
        status->mp_current_defaultRetryCount = status->mp_defaultRetryCount = param->defaultRetryCount;
    }
    if (mask & WM_MP_PARAM_MIN_POLL_BMP_MODE) {
        status->mp_minPollBmpMode = param->minPollBmpMode;
    }
    if (mask & WM_MP_PARAM_SINGLE_PACKET_MODE) {
        status->mp_singlePacketMode = param->singlePacketMode;
    }
    if (mask & WM_MP_PARAM_IGNORE_FATAL_ERROR_MODE) {
        status->mp_ignoreFatalErrorMode = param->ignoreFatalErrorMode;
        status->mp_current_ignoreFatalErrorMode = status->mp_ignoreFatalErrorMode;
    }
    if (mask & WM_MP_PARAM_IGNORE_SIZE_PRECHECK_MODE) {
        status->mp_ignoreSizePrecheckMode = param->ignoreSizePrecheckMode;
    }

    FUN_037cb534(enabled);
    return result;
}
