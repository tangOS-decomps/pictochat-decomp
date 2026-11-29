// decomp: module=arm7 addr=0x022c6ce8 name=OSi_UpdateVFrame
// flags: -O4,s -noThumb

// Records a new value of the monotonically-increasing counter at +4; if it went
// backwards the wrap count at +8 is bumped. Runs with IRQs masked and returns
// the (possibly bumped) wrap count.

extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int state);

typedef struct Ctr {
    int f0;
    int last;
    int wraps;
} Ctr;

extern Ctr G_0380520c;

int OSi_UpdateVFrame(int v)
{
    int state = OS_DisableInterrupts();
    if (v < G_0380520c.last) {
        G_0380520c.wraps = G_0380520c.wraps + 1;
    }
    G_0380520c.last = v;
    OS_RestoreInterrupts(state);
    return G_0380520c.wraps;
}
