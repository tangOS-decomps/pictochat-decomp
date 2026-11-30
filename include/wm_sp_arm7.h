// File-local data of the ARM7 wireless manager (NitroSDK wm_sp), by address.
#ifndef WM_SP_ARM7_H
#define WM_SP_ARM7_H

#include "include/nitro/wm/wm_sp.h"
#include "include/os_valarm.h"
#include "include/os_wram_arm7.h"

#ifdef __cplusplus
extern "C" {
#endif

extern WMSPWork G_023180dc;
#define wmspW G_023180dc

// The V-alarm WMSP_SetVAlarm arms for the MP exchanges.
extern OSVAlarm G_03807230;
#define wmspVAlarm G_03807230

// HW_WM_RSSI_POOL: a halfword in the shared main-memory area (0x027fff98,
// reached through its 0x02ffff98 mirror) that every RSSI sample is folded
// into; the ARM9 uses it as a random seed.
extern u16 G_02ffff98;
#define WM_RSSI_POOL G_02ffff98

// wm_sp helpers that still go by address.
void FUN_022ce658(void);            // restores the normal thread priorities
void FUN_022ce6b8(void);            // raises the thread priorities for MP
WMRequestSlot *FUN_022ce718(void);  // takes a free request slot, NULL if none
void FUN_022ce784(void);            // clears the MP packet sizes
void FUN_022cfa44(void *msg);       // frees a WL message to wmspW's heap
void FUN_022cfa90(void);            // queues request 0x2d (resume MP for mp_prevPollBitmap); reports 0x16 to the ARM9 if it cannot
void FUN_022cfcd8(void);            // creates the two wm_sp alarms

// The RSSI history in wmspW.
void WlRssi_Push(u32 rssi);
void WlRssi_Fill(u8 rssi);
int WlRssi_GetAverage(void);
u32 WlRssi_ToLinkLevel(u32 rssi);
void FUN_022d0f8c(int arg);         // not matched yet
void FUN_022d4470(void);            // WMSP_SendMaKeyData (not matched yet)
void FUN_022d4968(u16 pollBitmap);  // WMSP_SendMaMP (not matched yet)

#ifdef __cplusplus
}
#endif

#endif // WM_SP_ARM7_H
