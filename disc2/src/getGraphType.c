extern volatile s32 *gpuControlPort;
extern volatile s32 *gpuDataPort;

/**
 * Probes the GPU type through its status and data registers and returns a
 * small code describing it. mode bit 3 selects the DMA-capable path; the
 * return value tells the caller whether DMA is available (2/4) or not (0/1/3).
 */
s32 getGraphType(s32 mode) {
    s32 status;

    *gpuControlPort = 0x10000007;
    if ((*gpuDataPort & 0xFFFFFF) != 2) {
        *gpuDataPort = (*gpuControlPort & 0x3FFF) | 0xE1001000;
        status = *gpuDataPort;
        status = *gpuControlPort;
        if (!(status & 0x1000)) {
            return 0;
        }
        if (!(mode & 8)) {
            return 1;
        }
        *gpuControlPort = 0x20000504;
        return 2;
    }
    if (!(mode & 8)) {
        return 3;
    }
    *gpuControlPort = 0x09000001;
    return 4;
}
