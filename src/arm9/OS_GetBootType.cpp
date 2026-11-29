//cpp
// decomp: module=unk_autoload_0 addr=0x02332120 name=OS_GetBootType
#pragma thumb on
extern "C" {

typedef struct OSBootInfo {
    unsigned short bootType;
} OSBootInfo;

const OSBootInfo *OS_GetBootInfo(void);

// How the program was started (card, download play, ...).
unsigned short OS_GetBootType(void)
{
    return OS_GetBootInfo()->bootType;
}

}
