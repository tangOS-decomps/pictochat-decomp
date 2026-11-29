// decomp: module=unk_autoload_0 addr=0x02332d4e name=SVC_UncompressHuffmanFromDevice
#pragma thumb on
extern "C" asm void SVC_UncompressHuffmanFromDevice(void) {
    swi 0x13
    bx lr
}
