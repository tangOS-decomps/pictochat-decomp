//cpp
// decomp: module=unk_autoload_0 addr=0x0232b6b0 name=CommChannel_Clear
#pragma thumb on
struct State_0232b6b0 {
    unsigned char first;
    unsigned char active;
    volatile unsigned char count;
    unsigned char pad;
    void *buffer;
};
extern "C" {
extern void CommChannel_CancelAlarms(State_0232b6b0 *);
extern void MIi_CpuClearFast(int, void *, unsigned int);
extern void DC_StoreRange(void *, unsigned int);
void CommChannel_Clear(State_0232b6b0 *state)
{
    CommChannel_CancelAlarms(state);
    state->active = 0;
    unsigned int size = state->count * 0xe0;
    MIi_CpuClearFast(0, state->buffer, size);
    DC_StoreRange(state->buffer, state->count * 0xe0);
}
}
