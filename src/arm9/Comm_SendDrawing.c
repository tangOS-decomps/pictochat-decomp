// decomp: module=unk_autoload_0 addr=0x02329144 name=Comm_SendDrawing
#include "include/comm_queue.h"
#include "include/repeat_timer.h"
#include "include/comm_port.h"
#include "include/melody.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/comm_state.h"

#define DRAWING_PACKET_KIND     3
#define DRAWING_PACKET_VERSION  2

#define PAD_BUTTON_L    0x0200
#define PAD_KEY_UP      0x0040
#define PAD_KEY_LEFT    0x0020
#define PAD_KEY_DOWN    0x0080
#define PAD_KEY_RIGHT   0x0010

typedef struct {
    u8 kind;
    u8 version;
    u8 macAddress[6];
    Melody melody;                      /* 0x08: played when the drawing arrives */
    u8 pad_22[2];
    u8 image[1];                        /* 0x24 */
} DrawingPacket;

void Comm_SendDrawing(const u8 *image, int size)
{
    DrawingPacket *packet;

    if (CommPort_CanSend()) {
        packet = (DrawingPacket *)G_023a1500;
        MIi_CpuClearFast(0, packet, COMM_PACKET_BUFFER_SIZE);
        MI_CpuCopy8(Comm_GetMacAddress(), packet->macAddress, sizeof(packet->macAddress));
        packet->kind = DRAWING_PACKET_KIND;
        packet->version = DRAWING_PACKET_VERSION;
        MI_CpuCopy8(&G_0233ae70, &packet->melody, sizeof(Melody));
        if (Input_GetHeld(PAD_BUTTON_L)) {
            if (Input_GetHeld(PAD_KEY_UP)) {
                MI_CpuCopy8(&G_0233ae8c, &packet->melody, sizeof(Melody));
            } else if (Input_GetHeld(PAD_KEY_LEFT)) {
                MI_CpuCopy8(&G_0233aea6, &packet->melody, sizeof(Melody));
            } else if (Input_GetHeld(PAD_KEY_DOWN)) {
                MI_CpuCopy8(&G_0233aec0, &packet->melody, sizeof(Melody));
            } else if (Input_GetHeld(PAD_KEY_RIGHT)) {
                MI_CpuCopy8(&G_0233aeda, &packet->melody, sizeof(Melody));
            }
        }
        MI_CpuCopy8(image, packet->image, size);
        DC_StoreRange(packet, COMM_PACKET_BUFFER_SIZE);
        if (!CommPort_Send(packet, size + 0x24)) {     /* a refused send is simply dropped */
            return;
        }
    }
}
