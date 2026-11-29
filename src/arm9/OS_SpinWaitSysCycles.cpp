//cpp
// decomp: module=unk_autoload_0 addr=0x023320fc name=OS_SpinWaitSysCycles
extern "C" {

void OS_SpinWaitCpuCycles(unsigned int cycles);

// Busy-waits about this many system (33MHz) cycles; the CPU runs at twice
// that, and the call itself costs about 16 CPU cycles.
void OS_SpinWaitSysCycles(unsigned int cycles)
{
    unsigned int cpuCycles = cycles * 2;
    if (cpuCycles > 16)
        OS_SpinWaitCpuCycles(cpuCycles - 16);
}

}
