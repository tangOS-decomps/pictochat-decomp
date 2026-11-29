// decomp: module=arm7 addr=0x022c0fb4 name=WlTask_QueueRequest
// flags: -O4,s -noThumb

// If the request word at *p is non-zero, hands it to the queue at +0x200 of the
// ARM7 state block and raises event (2, 0xb).

extern void BufList_Append(void *queue, int req);
extern void WlTask_Add(int a, int b);

void WlTask_QueueRequest(int *p)
{
    if (*p != 0) {
        BufList_Append((void *)(*(int *)0x0380fff4 + 0x200), *p);
        WlTask_Add(2, 0xb);
    }
}
