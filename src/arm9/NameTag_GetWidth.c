#include "include/chat_scene.h"
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define NAME_TAG_BASE_WIDTH 0x37

int NameTag_GetWidth(void)
{
    return NameTag_GetExtraWidth(G_023a060c.width, 2) + NAME_TAG_BASE_WIDTH;
}
