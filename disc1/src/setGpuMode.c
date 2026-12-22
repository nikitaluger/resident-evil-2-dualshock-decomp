s32 setIntMask(s32 arg0);
void fillBytes(s8 *arg0, s8 arg1, s32 arg2);
s32 getGraphType(s32 arg0);
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern volatile s32 *gDmaDpcrReg;
extern s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueReadIndex;
extern s32 gGpuSavedIntMask;
extern s8 gGpuCommandLog[];
extern s8 gCdCmdRing[];

/**
 * Reinitialises the GPU and its DMA channel for a video mode: resets the command
 * queue, then for modes 0/5 resets the GPU and clears the command log and command
 * ring, or for modes 1/3 acknowledges the GPU IRQ and resets the command buffer.
 * Restores the interrupt mask and, for mode 0, returns the probed GPU type, else 0.
 */
s32 setGpuMode(s32 mode) {
    s32 modeIndex;
    s32 oldMask;

    oldMask = setIntMask(0U);
    gGpuTimeoutQueueReadIndex = 0;
    gGpuSavedIntMask = oldMask;
    gGpuTimeoutQueueA = gGpuTimeoutQueueReadIndex;
    modeIndex = mode & 7;
    switch (modeIndex) {
    case 0:
    case 5:
        *gDma2ChcrReg = 0x401;
        *gDmaDpcrReg |= 0x800;
        *gGpuStatusReg = 0;
        fillBytes(&gGpuCommandLog[0], 0, 0x100);
        fillBytes(&gCdCmdRing[0], 0, 0x1800);
        break;
    case 1:
    case 3:
        *gDma2ChcrReg = 0x401;
        *gDmaDpcrReg |= 0x800;
        *gGpuStatusReg = 0x02000000;
        *gGpuStatusReg = 0x01000000;
        break;
    default:
        break;
    }
    setIntMask(gGpuSavedIntMask);
    if (!(mode & 7)) {
        return getGraphType(mode);
    }
    return 0;
}
