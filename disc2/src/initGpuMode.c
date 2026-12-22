s32 setIntMask(s32 arg0);
void memset(s8 *arg0, s8 arg1, s32 arg2);
s32 getGraphType(s32 arg0);
extern volatile s32 *gpuControlPort;
extern volatile s32 *gDma2Chcr;
extern volatile s32 *g_dmaDpcrReg;
extern s32 gCdCmdWriteIdx;
extern volatile s32 gCdCmdReadIdx;
extern s32 savedIntMask;
extern s8 gGpuControlShadow[];
extern s8 cdCmdQueue[];

/**
 * Initialises the GPU and DMA for the mode in the low 3 bits of the argument.
 * It masks interrupts, resets the CD command queue, and for modes 0/5 fully
 * resets the GPU and clears the GPU and CD buffers, while modes 1/3 reset the
 * GPU command buffer; the saved interrupt mask is restored before returning.
 * Mode 0 also runs the extra GPU setup and returns its result.
 */
s32 initGpuMode(s32 mode) {
    s32 gpuMode;
    s32 var_v0; /* unused */
    s32 oldIntMask;

    oldIntMask = setIntMask(0U);
    gCdCmdReadIdx = 0;
    savedIntMask = (s32) oldIntMask;
    gCdCmdWriteIdx = gCdCmdReadIdx;
    gpuMode = mode & 7;
    switch (gpuMode) {
    case 0:
    case 5:
        /* full GPU reset and buffer clear */
        *gDma2Chcr = 0x401;
        *g_dmaDpcrReg |= DMA_DPCR_DMA2_ENABLE;
        *gpuControlPort = 0;
        memset(&gGpuControlShadow[0], 0, 0x100);
        memset(&cdCmdQueue[0], 0, 0x1800);
        break;
    case 1:
    case 3:
        /* reset the GPU command buffer only */
        *gDma2Chcr = 0x401;
        *g_dmaDpcrReg |= DMA_DPCR_DMA2_ENABLE;
        *gpuControlPort = 0x02000000;
        *gpuControlPort = 0x01000000;
        break;
    default:
        break;
    }
    setIntMask(savedIntMask);
    if (!(mode & 7)) {
        return getGraphType(mode);
    }
    return 0;
}
