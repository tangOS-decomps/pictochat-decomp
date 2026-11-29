//cpp
// decomp: module=unk_autoload_0 addr=0x0233212c name=OS_GetBootInfo
// Boot information the launcher leaves in main RAM (HW_WM_BOOT_BUF).
extern "C" {

typedef struct OSBootInfo {
    unsigned short bootType;
} OSBootInfo;

extern OSBootInfo G_02fffc40;

const OSBootInfo *OS_GetBootInfo(void)
{
    return &G_02fffc40;
}

}
