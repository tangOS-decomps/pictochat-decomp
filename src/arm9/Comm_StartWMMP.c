// decomp: module=unk_autoload_0 addr=0x0232b0d0 name=Comm_StartWMMP
extern int Comm_HasFailed(void);
extern void CommPort_Reset(void);
extern void CommSendQueue_Clear(void);
extern void Comm_OnDataEvent(void);
extern int WM_StartMPEx(void (*)(void), int, unsigned short, int, unsigned short, int, int, int, int, int, int);
extern void Comm_SetState(int);
extern int G_023bd698[];

void Comm_StartWMMP(void)
{
    if (Comm_HasFailed() == 0)
    {
        CommPort_Reset();
        CommSendQueue_Clear();

        G_023bd698[4] = 0;
        G_023bd698[8] = 0;
        G_023bd698[9] = 0;

        if (WM_StartMPEx(Comm_OnDataEvent,
                         G_023bd698[6],
                         ((unsigned short *)G_023bd698)[1],
                         G_023bd698[10],
                         ((unsigned short *)G_023bd698)[5],
                         4, 4, 1, 1, 1, 0) != 2)
        {
            Comm_SetState(0xC);
        }
    }
}
