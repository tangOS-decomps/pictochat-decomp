#ifndef NITRO_WM_WM_H
#define NITRO_WM_WM_H

// NitroSDK wm: the ARM9 wireless manager API (WM_*), which posts requests to
// the ARM7.

#include "include/nds/types.h"
#include "include/wm_work.h"

#ifdef __cplusplus
extern "C" {
#endif

int WM_Disconnect(WMCallbackFunc callback, u16 aid);
int WM_End(WMCallbackFunc callback);
int WM_EndMP(WMCallbackFunc callback);
int WM_EndParent(WMCallbackFunc callback);
int WM_EndScan(WMCallbackFunc callback);
u16 WM_GetAllowedChannel(void);
int WM_GetLinkLevel(void);
int WM_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo);
int WM_Reset(WMCallbackFunc callback);
int WM_SetGameInfo(WMCallbackFunc callback, const u16 *userGameInfo, u16 userGameInfoSize, u32 ggid, u16 tgid, u8 attr);
int WM_SetMPDataToPortEx(WMCallbackFunc callback, void *arg, const u16 *sendData, u16 sendDataSize, u16 destBitmap, u16 port, u16 prio);
int WM_SetParentParameter(WMCallbackFunc callback, const WMParentParam *pparam);
int WM_SetPortCallback(u16 port, WMCallbackFunc callback, void *arg);
int WM_StartConnectEx(WMCallbackFunc callback, const WMBssDesc *pInfo, const u8 *ssid, u32 powerSave, u16 authMode);
int WM_StartMPEx(WMCallbackFunc callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf, u16 sendBufSize, u16 mpFreq, u16 defaultRetryCount, int minPollBmpMode, int singlePacketMode, int fixFreqMode, int ignoreFatalError);
int WM_StartParent(WMCallbackFunc callback);
int WM_StartScan(WMCallbackFunc callback, const WMScanParam *param);
int WMi_CheckIdle(void);
int WMi_CheckInitialized(void);
int WMi_CheckStateEx(s32 paramNum, ...);
int WMi_InitCore(void *sysBuf, u16 dmaNo, u32 bufSize);
void WMi_OnExit(void *arg);

WMArm9Buf *WMi_GetSystemWork(void);                  // returns the WM work area
void WMi_SetCallbackTable(int apiid, WMCallbackFunc callback);
int WMi_SendCommand(int apiid, u16 paramNum, ...); // posts a command to the ARM7
int WM_Init(void *wmSysBuf, u16 dmaNo);
void WMi_RegisterExitCallback(void);
u16 WM_GetConnectedAIDs(void);                        // connected AID bitmap
u16 WM_GetAID(void);                        // own AID
int WMi_SendCommandDirect(const void *req, u32 size);   // posts a request record to the ARM7
int WMi_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo, u32 miscFlags);
int WMi_StartParentEx(WMCallbackFunc callback, u32 powerSave);
int WM_GetMPSendBufferSize(void);
int WM_GetMPReceiveBufferSize(void);
int WMi_StartMPEx(WMCallbackFunc callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf,
                  u16 sendBufSize, const WMMPTmpParam *tmpParam);

#ifdef __cplusplus
}
#endif

#endif // NITRO_WM_WM_H
