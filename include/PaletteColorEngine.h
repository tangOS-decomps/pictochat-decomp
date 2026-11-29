#ifndef PALETTE_COLOR_ENGINE_H
#define PALETTE_COLOR_ENGINE_H

extern "C" {
    void RepeatTimer_InitDefault(char *p);
    void RepeatTimer_Step(void *c);
    void RepeatTimer_Reset(char *p);
    int RepeatTimer_HasFired(unsigned short *p);
}

class PaletteColorEngine {
private:
    unsigned short m_cur;   // 0x0
    unsigned short m_lo;    // 0x2
    unsigned short m_hi;    // 0x4
    unsigned short m_flag;  // 0x6

public:
    inline void InitBounds() { RepeatTimer_InitDefault((char *)this); }
    inline void StepAnimation() { RepeatTimer_Step((void *)this); }
    inline void ResetState() { RepeatTimer_Reset((char *)this); }
    inline int GetActiveColor() const { return RepeatTimer_HasFired((unsigned short *)this); }
};

#endif // PALETTE_COLOR_ENGINE_H
