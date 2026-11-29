#ifndef NNS_SNDARC_STRM_H
#define NNS_SNDARC_STRM_H

// Sound archive stream players (sndarc_stream.c): four slots, each wrapping
// an NNSSndStrm with a volume fader and the state the per-frame update reads.

#include "include/nns_snd.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

#define NNS_SND_ARC_STRM_PLAYER_NUM 4

typedef struct NNSSndArcStrmPlayer NNSSndArcStrmPlayer;
typedef void (*NNSSndArcStrmCallback)(NNSSndArcStrmPlayer *player);

struct NNSSndArcStrmPlayer {
    NNSSndStrm strm;                    // 0x000
    u8 unk_strm[0xf0 - sizeof(NNSSndStrm)];
    NNSSndFader fader;                  // 0x0f0
    u8 unk_100[0x18];
    int activeFlag:1;                   // 0x118
    int playFlag:1;
    int startReqFlag:1;
    int stopOnFadeFlag:1;
    void *unk_11c;                      // 0x11c: the stream stops when this is NULL
    void *unk_120;                      // 0x120: a start request waits until this is set
    u8 unk_124[4];
    int channelRefCount;                // 0x128: the stream's channels are freed at 0
    u8 unk_12c[0x28];
    struct NNSSndArcStrmHandle *handle; // 0x154 (handle->player points back here)
    u8 unk_158[4];
    int volume;                         // 0x15c
    int unk_160;                        // 0x160: second volume term
    int curVolume;                      // 0x164: last volume sent to the stream
    u8 unk_168[8];
    NNSSndArcStrmCallback releaseCallback;  // 0x170
    u8 unk_174[4];
    NNSSndArcStrmCallback stopCallback; // 0x178
};

typedef struct NNSSndArcStrmHandle {
    NNSSndArcStrmPlayer *player;
} NNSSndArcStrmHandle;

// A queued request naming the player it is for; free ones sit on G_023bf05c.
typedef struct NNSiSndArcStrmCommand {
    NNSFndLink link;                    // 0x00
    NNSSndArcStrmPlayer *player;        // 0x08
} NNSiSndArcStrmCommand;

extern NNSFndList G_023bf05c;
#define sFreeCommandList G_023bf05c

// Something else that keeps its own command list and mutex for the streams,
// laid out like the pair at G_023c0738/G_023c0750 but at the end of its work.
typedef struct NNSiSndArcStrmPeerWork {
    u8 unk_0000[0x10c8];
    OSMutex mutex;                      // 0x10c8
    NNSFndList commandList;             // 0x10e0
} NNSiSndArcStrmPeerWork;

typedef struct NNSiSndArcStrmPeer {
    u32 unk_0;
    NNSiSndArcStrmPeerWork *work;       // 0x04: NULL until set up
} NNSiSndArcStrmPeer;
extern NNSiSndArcStrmPeer G_023bf050;

extern OSMutex G_023c0738;              // guards the stream players
extern NNSFndList G_023c0750;           // pending command list

void NNS_SndStrmFreeChannel(NNSSndStrm *strm);

extern NNSSndArcStrmPlayer G_023bf080[NNS_SND_ARC_STRM_PLAYER_NUM];
#define sStrmPlayer G_023bf080

void NNS_SndStrmStart(NNSSndStrm *strm);
void NNS_SndStrmStop(NNSSndStrm *strm);
void NNS_SndStrmSetVolume(NNSSndStrm *strm, int volume);

void NNSi_SndArcStrmShutdownPlayer(NNSSndArcStrmPlayer *player);
void NNSi_SndArcStrmStopPlayer(NNSSndArcStrmPlayer *player);
void NNSi_SndArcStrmReleasePlayer(NNSSndArcStrmPlayer *player);
void NNSi_SndArcStrmReleaseChannel(NNSSndArcStrmPlayer *player);
void NNSi_SndArcStrmCancelCommands(NNSFndList *list, NNSSndArcStrmPlayer *player);
void NNSi_SndArcStrmFreeCommand(NNSiSndArcStrmCommand *command);

#ifdef __cplusplus
}
#endif

#endif // NNS_SNDARC_STRM_H
