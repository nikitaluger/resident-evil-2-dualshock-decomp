/* identical to func_8009236C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *gpuDataPort;
extern volatile s32 *gGpuRegs;

s32 func_80092324(s32 *arg0, s32 arg1) {
    s32 i;
    *gGpuRegs = 0x04000000;
    for (i = arg1 - 1; i != -1; i--) {
        *gpuDataPort = *arg0++;
    }
    return 0;
}
