// decomp: module=arm7 addr=0x022c02a8 name=Reset_OnNotify
// flags: -O4,s

// Runs the callback Reset_Init stored at 0x0380f6d8 when both arguments are 1.
// Reset_Init registers this function (as 0x0380f65c, its WRAM address).

#pragma thumb on
typedef void (*Callback)(void);
void Reset_OnNotify(int a, int b)
{
    Callback cb;
    if (a == 1 && b == 1) {
        cb = *(Callback *)0x0380f6d8;
        if (cb != 0)
            cb();
    }
}
