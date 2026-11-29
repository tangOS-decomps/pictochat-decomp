// decomp: module=arm7 addr=0x022c02c8 name=Boot_CopyDownloadRegions
// flags: -O4,s

// On a download-play boot (boot type 2 at 0x02fffc40), copies the region table
// at 0x023fe840 in two passes (flag 0, then flag 1). Reset_DoBoot calls it
// through its WRAM address 0x0380f67c.

#pragma thumb on
extern void Boot_CopyRegions(void *set, unsigned int flag);
void Boot_CopyDownloadRegions(void)
{
    if (*(volatile unsigned short *)0x02fffc40 == 2) {
        Boot_CopyRegions((void *)0x023fe840, 0);
        Boot_CopyRegions((void *)0x023fe840, 1);
    }
}
