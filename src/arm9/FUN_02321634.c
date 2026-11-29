// decomp: module=unk_autoload_0 addr=0x02321634 name=FUN_02321634
#pragma thumb on

extern int StringTable_GetMessageId(int d);
extern void TextSprite_Init(int a, int b, int c, int d, int e, int f, int g, int h);

void FUN_02321634(int a, int b, int c, int d)
{
    int t = StringTable_GetMessageId(d);
    TextSprite_Init(a, b, c, t, d, 0, 1, -1);
}
