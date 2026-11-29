//cpp
// decomp: module=unk_autoload_0 addr=0x02329144 name=Comm_SendDrawing
#include "include/game_common.h"

#pragma thumb on

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {

#define DRAWING_PACKET_KIND     3
#define DRAWING_PACKET_VERSION  2
#define DRAWING_PACKET_SIZE     0x4000
#define DRAWING_LABEL_SIZE      0x1a

#define PAD_BUTTON_L    0x0200
#define PAD_KEY_UP      0x0040
#define PAD_KEY_LEFT    0x0020
#define PAD_KEY_DOWN    0x0080
#define PAD_KEY_RIGHT   0x0010

typedef struct {
    u8 kind;
    u8 version;
    u8 macAddress[6];
    u16 label[DRAWING_LABEL_SIZE / 2];  /* 0x08 */
    u8 pad_22[2];
    u8 image[1];                        /* 0x24 */
} DrawingPacket;

extern u8 G_023a1500[];
extern const u16 G_0233ae70[];          /* default label */
extern const u16 G_0233ae8c[];          /* labels picked by holding L and a direction */
extern const u16 G_0233aea6[];
extern const u16 G_0233aec0[];
extern const u16 G_0233aeda[];

BOOL CommPort_CanSend(void);
void *Comm_GetMacAddress(void);
int Input_GetHeld(int mask);
BOOL CommPort_Send(const void *data, u32 size);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);
void MI_CpuCopy8(const void *src, void *dest, u32 size);

void Comm_SendDrawing(const u8 *image, int size)
{
    DrawingPacket *packet;

    if (CommPort_CanSend()) {
        packet = (DrawingPacket *)G_023a1500;
        MIi_CpuClearFast(0, packet, DRAWING_PACKET_SIZE);
        MI_CpuCopy8(Comm_GetMacAddress(), packet->macAddress, sizeof(packet->macAddress));
        packet->kind = DRAWING_PACKET_KIND;
        packet->version = DRAWING_PACKET_VERSION;
        MI_CpuCopy8(G_0233ae70, packet->label, DRAWING_LABEL_SIZE);
        if (Input_GetHeld(PAD_BUTTON_L)) {
            if (Input_GetHeld(PAD_KEY_UP)) {
                MI_CpuCopy8(G_0233ae8c, packet->label, DRAWING_LABEL_SIZE);
            } else if (Input_GetHeld(PAD_KEY_LEFT)) {
                MI_CpuCopy8(G_0233aea6, packet->label, DRAWING_LABEL_SIZE);
            } else if (Input_GetHeld(PAD_KEY_DOWN)) {
                MI_CpuCopy8(G_0233aec0, packet->label, DRAWING_LABEL_SIZE);
            } else if (Input_GetHeld(PAD_KEY_RIGHT)) {
                MI_CpuCopy8(G_0233aeda, packet->label, DRAWING_LABEL_SIZE);
            }
        }
        MI_CpuCopy8(image, packet->image, size);
        CP15::FlushDataCache((u32)packet, DRAWING_PACKET_SIZE);
        if (!CommPort_Send(packet, size + 0x24)) {     /* a refused send is simply dropped */
            return;
        }
    }
}

}
