//cpp
// decomp: module=unk_autoload_0 addr=0x0232575c name=SubScreen_ResetBgOffsets

#pragma thumb on
extern "C" {
void SubScreen_ResetBgOffsets(void) {
    int *p = (int *)0x04001014;
    p[0] = 0x01EE0000;
    p[1] = 0x01A001EA;
}
}
