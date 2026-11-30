#pragma optimize_for_size on
#include "include/text_sprite.h"

extern void TextSprite_LoadCharacters(TextSprite *sprite);

void TextCanvas_LoadPendingSprites(TextCanvas *canvas)
{
    TextSprite *sprite = NULL;

    while ((sprite = NNS_FndGetNextListObject(&canvas->sprites, sprite)) != NULL) {
        if (!sprite->loaded) {
            TextSprite_LoadCharacters(sprite);
        }
    }
}
