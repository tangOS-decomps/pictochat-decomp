// flags: -noThumb
extern short G_04808040[];
int WlHw_SetPowerForce(int a) {
    G_04808040[0] = (short)a;
    return 0;
}

