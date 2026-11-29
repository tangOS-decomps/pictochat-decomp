// decomp: module=arm7 addr=0x022c7504 name=MATH_CountPopulation
// flags: -O4,s

#pragma thumb on

unsigned char MATH_CountPopulation(unsigned int x)
{
    x = x - ((x >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = x + (x >> 4);
    x &= 0x0f0f0f0f;
    x = x + (x >> 8);
    x = x + (x >> 16);
    return (unsigned char)x;
}
