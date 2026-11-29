//cpp
// decomp: module=unk_autoload_0 addr=0x02329994 name=Comm_GetMacAddress

// Returns the address of G_023bd604 when Comm_GetState reports non-zero, else
// null. The pool word is the address itself, not its contents.

#pragma thumb on
extern "C" {
extern int Comm_GetState(void);
extern int G_023bd604[];
void *Comm_GetMacAddress(void)
{
    if (Comm_GetState() == 0) return 0;
    return G_023bd604;
}
}
