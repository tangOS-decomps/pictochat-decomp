// decomp: module=arm7 addr=0x022e2e4c name=WlWork_ReadFirmwareData
// flags: -O4,s -noThumb

// Copies n entries out of the table at +0x318, translating each one through
// WlMem_ReadByte on the way in and WlMem_WriteByte on the way out. Does nothing
// when the table has not been installed.

typedef struct State {
    char pad[0x318];
    unsigned char *f318;
} State;

extern int WlMem_ReadByte(unsigned char *src);
extern void WlMem_WriteByte(unsigned char *dst, int v);

void WlWork_ReadFirmwareData(int index, int n, unsigned char *dst) {
    unsigned char *src = (*(State **)0x0380fff4)->f318;
    if (src == 0) return;
    src = src + index - 0x2a;
    while (n != 0) {
        int v = WlMem_ReadByte(src);
        src++;
        WlMem_WriteByte(dst, v);
        dst++;
        n--;
    }
}
