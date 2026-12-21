extern volatile s32 *gGpuDataReg;
extern volatile s32 *gGpuStatusReg;

/**
 * Sends `count` words from `data` to the GPU data register after setting the GPU
 * status register to 0x04000000 (GPU DMA command send helper).
 */
s32 gpuSendDmaWords(s32 *data, s32 count) {
    s32 i;

    *gGpuStatusReg = 0x04000000;
    for (i = count - 1; i != -1; i--) {
        *gGpuDataReg = *data++;
    }
    return 0;
}
