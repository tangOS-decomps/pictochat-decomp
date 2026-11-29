// decomp: module=arm7 addr=0x022d6414 name=WMSP_SetMPParameter
// flags: -noThumb

// API 0x23: applies the MP parameter block that follows the request word and
// replies with the result code and the parameters as they were before.

extern int WMSP_SetMPParameterCore(void *src, void *out);
extern void *FUN_037d14bc(void);
extern void FUN_037d1464(void *msg);
extern void FUN_037cb8b4(const void *src, void *dst, unsigned int len);

typedef struct Report {
    unsigned short cmd;
    unsigned short status;
    int handle;
    char body[0x1c];
} Report;

void WMSP_SetMPParameter(int *ctx)
{
    char buf[0x1c];
    int status = WMSP_SetMPParameterCore(ctx + 1, buf);
    Report *msg = (Report *)FUN_037d14bc();

    msg->cmd = 0x23;
    msg->status = status;
    msg->handle = ctx[1];
    FUN_037cb8b4(buf, msg->body, 0x1c);
    FUN_037d1464(msg);
}
