extern "C" {
// decomp: module=arm7 addr=0x022d7d1c name=WlHw_SetPowerForce
extern short G_04808040[];
int WlHw_SetPowerForce(int a) {
    G_04808040[0] = (short)a;
    return 0;
}

}
