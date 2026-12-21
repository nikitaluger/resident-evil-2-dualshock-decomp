/* identical to func_80092408 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *gpuDataPort;
extern s32 *gGpuRegs;

s32 gpuReadParam(s32 arg0) {
    *gGpuRegs = arg0 | 0x10000000;
    return *gpuDataPort & 0xFFFFFF;
}
