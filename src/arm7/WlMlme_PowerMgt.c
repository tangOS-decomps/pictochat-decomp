// decomp: module=arm7 addr=0x022da75c name=WlMlme_PowerMgt
// flags: -O4,s -noThumb

// Handler for the "set power-save mode" request: stamps result code 9 into the
// reply block, rejects any of the three boolean fields being out of range with
// error 5, then applies the power-save flag and pushes the resulting sleep mode
// out through WlHw_SetPowerForce / WlHw_SetPowerState.

extern int WlParam_SetPowerMgtMode(unsigned short enable);
extern int WlHw_SetPowerForce(int mode);
extern unsigned int WlHw_SetPowerState(unsigned int value);

typedef struct PsReq {
    char pad[0x10];
    unsigned short enable;  /* 0x10 */
    unsigned short deep;    /* 0x12 */
    unsigned short extra;   /* 0x14 */
} PsReq;

typedef struct Reply {
    unsigned short pad;
    unsigned short code;    /* 0x02 */
} Reply;

int WlMlme_PowerMgt(PsReq *req, Reply *reply)
{
    reply->code = 9;

    if (req->enable > 1) {
        return 5;
    }
    if (req->deep > 1) {
        return 5;
    }
    if (req->extra > 1) {
        return 5;
    }

    WlParam_SetPowerMgtMode(req->enable);

    if (req->enable == 1) {
        if (req->deep == 1) {
            WlHw_SetPowerForce(0x8001);
        } else {
            WlHw_SetPowerForce(0);
        }
        *(unsigned short *)((*(char **)0x0380fff4) + 0x358) = req->extra;
    } else {
        WlHw_SetPowerForce(0x8000);
        WlHw_SetPowerState(2);
    }
    return 0;
}
