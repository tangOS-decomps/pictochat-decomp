// decomp: module=arm7 addr=0x022c5a50 name=OSi_InitArenaRange
// flags: -O4,s -noThumb
//
// Caches the two per-id region answers into the shared-WRAM tables at
// 0x02fffdc4 and 0x02fffda0, so later queries can read them without
// recomputing.

extern void *OS_GetInitArenaHi(int id);
extern void *OS_GetInitArenaLo(int id);

void OSi_InitArenaRange(int id)
{
    ((void **)0x02fffdc4)[id] = OS_GetInitArenaHi(id);
    ((void **)0x02fffda0)[id] = OS_GetInitArenaLo(id);
}
