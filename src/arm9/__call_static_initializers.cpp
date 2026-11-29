//cpp
// decomp: module=unk_autoload_0 addr=0x02336200 name=__call_static_initializers
// verify: python tools/match.py --c src/arm9/__call_static_initializers.cpp --func __call_static_initializers --addr 0x02336200 --size 0x1c --module unk_autoload_0 --version 2.0/sp1

// Runs the null-terminated initialiser table parked at 0x02001094.

#pragma thumb on
extern "C" {
typedef void (*VoidFn)(void);
void __call_static_initializers(void)
{
    VoidFn *p = (VoidFn *)0x02001094;
    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}
}
