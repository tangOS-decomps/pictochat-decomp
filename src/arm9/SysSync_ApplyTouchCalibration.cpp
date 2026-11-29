//cpp
// decomp: module=unk_autoload_0 addr=0x0232d32c name=SysSync_ApplyTouchCalibration
#pragma thumb on
#include "include/sys_sync.h"

typedef struct TPCalibrateParam {
    s16 x0;
    s16 y0;
    s16 xDotSize;
    s16 yDotSize;
} TPCalibrateParam;

// Touch-screen calibration points in the NVRAM user info copy.
#define USER_INFO_TP_RAW_X1 (*(u16 *)0x02fffcd8)
#define USER_INFO_TP_RAW_Y1 (*(u16 *)0x02fffcda)
#define USER_INFO_TP_DX1 (*(u8 *)0x02fffcdc)
#define USER_INFO_TP_DY1 (*(u8 *)0x02fffcdd)
#define USER_INFO_TP_RAW_X2 (*(u16 *)0x02fffcde)
#define USER_INFO_TP_RAW_Y2 (*(u16 *)0x02fffce0)
#define USER_INFO_TP_DX2 (*(u8 *)0x02fffce2)
#define USER_INFO_TP_DY2 (*(u8 *)0x02fffce3)

extern "C" int TP_CalcCalibrateParam(TPCalibrateParam *param, u16 rawX1, u16 rawY1, u16 dx1, u16 dy1,
                            u16 rawX2, u16 rawY2, u16 dx2, u16 dy2);
extern "C" void TP_SetCalibrateParam(const TPCalibrateParam *param);

extern "C" void SysSync_ApplyTouchCalibration(void)
{
    TPCalibrateParam param;

    TP_CalcCalibrateParam(&param, USER_INFO_TP_RAW_X1, USER_INFO_TP_RAW_Y1, USER_INFO_TP_DX1, USER_INFO_TP_DY1,
                 USER_INFO_TP_RAW_X2, USER_INFO_TP_RAW_Y2, USER_INFO_TP_DX2, USER_INFO_TP_DY2);
    TP_SetCalibrateParam(&param);
}
