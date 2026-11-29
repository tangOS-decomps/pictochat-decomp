// decomp: module=unk_autoload_0 addr=0x02329338 name=ChatComm_SendProfile
#include "include/owner_info.h"

#pragma thumb on
#pragma optimize_for_size on



typedef struct {
    u8 month;
    u8 day;
} OwnerBirthday;

#define OWNER_BIRTHDAY ((const OwnerBirthday *)0x02fffc83)
#define COMM_BUFFER_SIZE 0x4000
#define PACKET_PROFILE 3

/* What a console sends about its owner when it enters or leaves a room. */
typedef struct {
    u8 type;
    u8 joining;
    u8 macAddress[6];
    u16 nickname[10];       /* 0x08 */
    u16 comment[0x1a];      /* 0x1c */
    u16 color;              /* 0x50 */
    u8 birthMonth;          /* 0x52 */
    u8 birthDay;            /* 0x53 */
} ProfilePacket;

extern u8 G_023a1500[COMM_BUFFER_SIZE];   /* the outgoing packet buffer */

BOOL CommPort_CanSend(void);
void DC_StoreRange(const void *start, u32 size);
const u8 *Comm_GetMacAddress(void);
BOOL CommPort_Send(const void *data, u32 size);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);
void MI_CpuCopy8(const void *src, void *dest, u32 size);
void wcsncpy(u16 *dest, const u16 *src, u32 length);
u16 *Owner_LoadNickname(void);
u16 *Owner_LoadComment(void);
int Owner_GetFavoriteColor(void);

BOOL ChatComm_SendProfile(BOOL leaving)
{
    ProfilePacket *packet;

    if (CommPort_CanSend()) {
        packet = (ProfilePacket *)G_023a1500;
        MIi_CpuClearFast(0, packet, COMM_BUFFER_SIZE);
        MI_CpuCopy8(Comm_GetMacAddress(), packet->macAddress, sizeof(packet->macAddress));
        packet->type = PACKET_PROFILE;
        if (leaving) {
            packet->joining = FALSE;
        } else {
            packet->joining = TRUE;
        }
        wcsncpy(packet->nickname, Owner_LoadNickname(), 10);
        wcsncpy(packet->comment, Owner_LoadComment(), 0x1a);
        packet->color = Owner_GetFavoriteColor();
        packet->birthMonth = OWNER_BIRTHDAY->month;
        packet->birthDay = OWNER_BIRTHDAY->day;
        DC_StoreRange(packet, COMM_BUFFER_SIZE);
        if (CommPort_Send(packet, sizeof(ProfilePacket))) {
            return TRUE;
        }
    }
    return FALSE;
}

