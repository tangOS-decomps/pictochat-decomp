// ARM7 sound channel registers and the snd_channel.c statics, as laid out in this binary.
#ifndef SND_CHANNEL_ARM7_H
#define SND_CHANNEL_ARM7_H

extern unsigned char G_038052e0[16];   /* original pan per channel */
extern int G_03804944;                 /* master pan, -1 when off */
extern unsigned char G_038052f0[16];   /* original volume per channel */
extern int G_038052dc;                 /* surround decay amount */

extern int SND_CalcSurroundDecay(int volume, int pan);

#define REG_SOUNDxCNT(ch)       (*(volatile unsigned int *)(((ch) << 4) + 0x04000400))
#define REG_SOUNDxCNT_VOLS(ch)  (*(volatile unsigned short *)(((ch) << 4) + 0x04000400))
#define REG_SOUNDxCNT_VOL(ch)   (*(volatile unsigned char *)(((ch) << 4) + 0x04000400))
#define REG_SOUNDxCNT_PAN(ch)   (*(volatile unsigned char *)(((ch) << 4) + 0x04000402))
#define REG_SOUNDxCNT_E(ch)     (*(volatile unsigned char *)(((ch) << 4) + 0x04000403))
#define REG_SOUNDxTMR(ch)       (*(volatile unsigned short *)(((ch) << 4) + 0x04000408))

#endif
