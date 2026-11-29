// decomp: module=unk_autoload_0 addr=0x02321684 name=FUN_02321684
#pragma thumb on

extern int StringTable_GetMessageId(int d);
extern void TextSprite_Init(int a, int b, int c, int d, int e, int f, int g, int h);

void FUN_02321684(void *self, int b, int c)
{
    TextSprite_Init(*(int *)((char *)self + 0x24), self, b, (unsigned short)StringTable_GetMessageId(c), c, 0, 0, -1);
}
