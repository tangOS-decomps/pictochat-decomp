// decomp: module=arm7 addr=0x022da128 name=WlHw_SetStationBit
// flags: -O4,s -noThumb

// Sets this port's bit in the hardware key map at 0x0480425c + the base offset
// held at +0x3d8, under the usual 0x01000000 critical section, but only while
// the port is idle (state 0x40) and not already masked out by +0x534. Port 0
// owns the low byte on its own; other ports index by translated association id.

extern unsigned char *G_0380fff4;

extern int WlWork_GetStationState(int port);
extern unsigned int WlWork_GetStationAid(int port);
extern unsigned char WlMem_ReadByte(unsigned char *addr);
extern void WlMem_WriteByte(unsigned char *addr, unsigned char value);
extern int FUN_037c9084(int lock);
extern void FUN_037c904c(int token);

void WlHw_SetStationBit(int port)
{
    unsigned char *map;
    int token;
    unsigned int bit;

    if (WlWork_GetStationState(port) != 0x40) {
        return;
    }
    if ((*(unsigned short *)(G_0380fff4 + 0x534) & (1 << port)) != 0) {
        return;
    }

    map = (unsigned char *)0x0480425c + *(unsigned short *)(G_0380fff4 + 0x3d8);
    token = FUN_037c9084(0x01000000);
    if (port == 0) {
        WlMem_WriteByte(map + 4, (unsigned char)(WlMem_ReadByte(map + 4) | 1));
    } else {
        bit = WlWork_GetStationAid(port);
        map = map + 5 + (bit >> 3);
        WlMem_WriteByte(map, (unsigned char)(WlMem_ReadByte(map) | (1 << (bit & 7))));
    }
    FUN_037c904c(token);
}
