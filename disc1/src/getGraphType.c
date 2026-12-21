extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gGpuDataReg;

/**
 * Probes the GPU type: sends an info request through GPUSTAT, reads the info word back from the GPU
 * data port, then checks the status register and programs a small mode-dependent setup. Returns a
 * graph type code 0-4 (higher values for the alternate mode selected by bit 3) that setGpuMode passes
 * back to its caller.
 */
s32 getGraphType(s32 mode) {
    s32 status;

    *gGpuStatusReg = 0x10000007;
    if ((*gGpuDataReg & 0xFFFFFF) != 2) {
        *gGpuDataReg = (*gGpuStatusReg & 0x3FFF) | 0xE1001000;
        status = *gGpuDataReg;
        status = *gGpuStatusReg;
        if (!(status & 0x1000)) {
            return 0;
        }
        if (!(mode & 8)) {
            return 1;
        }
        *gGpuStatusReg = 0x20000504;
        return 2;
    }
    if (!(mode & 8)) {
        return 3;
    }
    *gGpuStatusReg = 0x09000001;
    return 4;
}
