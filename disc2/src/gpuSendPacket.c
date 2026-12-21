/* identical to func_800923BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern volatile s32 *gGpuRegs;
extern volatile s32 *dma2Madr;
extern volatile s32 *dma2Bcr;
extern volatile s32 *gDma2Chcr;

void gpuSendPacket(s32 arg0) {
    *gGpuRegs = 0x04000002;
    *dma2Madr = arg0;
    *dma2Bcr = 0;
    *gDma2Chcr = 0x01000401;
}
