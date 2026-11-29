// decomp: module=unk_autoload_0 addr=0x02328d08 name=SubScreen_SetDimmed
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BLDCNT (*(vu16 *)0x04001050)
#define DISPCNT_WINDOW_MASK 0xE000
#define DISPCNT_OBJ_WINDOW 0x8000
#define PLANE_ALL 0x1f
#define BLEND_PLANES_ALL 0x3f
#define DIM_BRIGHTNESS (-7)

void G2S_SetWndOutsidePlane(int planes, BOOL effect);
void G2S_SetWndOBJInsidePlane(int planes, BOOL effect);
void G2x_SetBlendBrightness_(volatile u16 *blendReg, int planes, int brightness);

/* Darkens the whole sub screen except what the OBJ window covers. */
void SubScreen_SetDimmed(BOOL dim)
{
    if (dim) {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_WINDOW_MASK) | DISPCNT_OBJ_WINDOW;
        G2S_SetWndOutsidePlane(PLANE_ALL, TRUE);
        G2S_SetWndOBJInsidePlane(PLANE_ALL, FALSE);
        G2x_SetBlendBrightness_(&REG_DB_BLDCNT, BLEND_PLANES_ALL, DIM_BRIGHTNESS);
    } else {
        G2S_SetWndOutsidePlane(PLANE_ALL, TRUE);
        G2S_SetWndOBJInsidePlane(PLANE_ALL, TRUE);
        REG_DB_BLDCNT = 0;
    }
}
