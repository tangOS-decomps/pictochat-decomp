// decomp: module=arm7 addr=0x022c02a8 name=Reset_OnNotify
// flags: -O4,s

// Runs the callback Reset_Init stored at 0x0380f6d8 when both arguments are 1.
// Reset_Init registers this function (as 0x0380f65c, its WRAM address).
// This block runs 0x0154f3b4 above its ROM address, so the call through
// __call_via_r0 (0x037fbec4 in WRAM) is named by its ROM-space target.

#pragma thumb on
typedef void (*Callback)(void);
extern void FUN_022acb10(Callback cb);

void Reset_OnNotify(int a, int b)
{
    Callback cb;
    if (a == 1 && b == 1) {
        cb = *(Callback *)0x0380f6d8;
        if (cb != 0)
            FUN_022acb10(cb);
    }
}
