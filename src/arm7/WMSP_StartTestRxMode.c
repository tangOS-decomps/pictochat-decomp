// decomp: module=arm7 addr=0x022d6988 name=WMSP_StartTestRxMode
// flags: -O4,s -noThumb
//
// API 0x29: receive test mode is not built into this firmware, so the
// request is answered with error 4 straight away (like WMSP_StopTestRxMode).
#include "include/os_wram_arm7.h"

typedef struct Ind {
    unsigned short apiid;
    unsigned short errcode;
} Ind;

void WMSP_StartTestRxMode(void *req)
{
    Ind *ind = (Ind *)FUN_037d14bc();

    ind->apiid = 0x29;
    ind->errcode = 4;
    FUN_037d1464(ind);
}
