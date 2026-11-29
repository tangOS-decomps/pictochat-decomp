//cpp
extern "C" {
// decomp: module=arm7 addr=0x022c8280 name=SND_ReleaseExChannel
void SND_ReleaseExChannel(char *p)
{
    p[2] = 3;
}

}
