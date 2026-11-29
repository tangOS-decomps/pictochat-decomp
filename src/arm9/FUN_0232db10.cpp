//cpp
// decomp: module=unk_autoload_0 addr=0x0232db10 name=FUN_0232db10
#pragma thumb on
#include "include/font.h"

typedef struct FontUnk {
    void *unk_00;
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    void *unk_0c;
} FontUnk;

extern "C" void FUN_0232db10(FontUnk *obj, void *a, int b, int c, int d, void *e)
{
    obj->unk_00 = a;
    obj->unk_04 = b;
    obj->unk_06 = c;
    obj->unk_08 = d;
    obj->unk_0c = e;
}
