void gpuResetTimeout(void);
s32 gpuCheckTimeout(void);
extern s16 gGpuScreenW;
extern s16 gGpuScreenH;
extern volatile s32 *gGpuDataReg;
extern volatile s32 *gGpuStatusReg;
extern volatile s32 **gDma2MadrReg;
extern volatile s32 *gDma2BcrReg;
extern volatile s32 *gDma2ChcrReg;

/**
 * Reads a rectangular VRAM region into CPU memory via GPU DMA (PSX StoreImage). Clamps size to the
 * screen, issues the GP0(C0) VRAM-to-CPU transfer command, drains remaining words from GPUDATA, then
 * starts DMA2 for full blocks. Returns 0 on success or -1 on timeout/invalid size.
 */
s32 StoreImage(void *rect, s32 *dst) {
    s16 width;
    s16 height;
    s16 clampedH;
    s16 clampedW;
    char *out;
    s32 wordCount;
    s32 wordCountTmp;
    s32 pixelCount;
    s32 bcr;
    s32 remainder;
    s32 blocks;
    s32 shiftedH;

    out = (char *)dst;
    gpuResetTimeout();
    width = ((s16 *)rect)[2];
    if (width >= 0) {
        clampedW = width;
        if (gGpuScreenW < width) {
            clampedW = gGpuScreenW;
        }
    } else {
        clampedW = 0;
    }
    ((s16 *)rect)[2] = clampedW;
    height = ((s16 *)rect)[3];
    if (height >= 0) {
        clampedH = height;
        if (gGpuScreenH < height) {
            clampedH = gGpuScreenH;
        }
    } else {
        clampedH = 0;
    }
    shiftedH = clampedH << 0x10;
    pixelCount = (((s16 *)rect)[2] * (shiftedH >> 0x10)) + 1;
    ((s16 *)rect)[3] = clampedH;
    wordCount = pixelCount / 2;

    if (wordCount <= 0) {
        return -1;
    }
    remainder = wordCount % 16;
    blocks = wordCount / 16;
    {
        if (!(*gGpuStatusReg & 0x04000000)) {
            do {
                if (gpuCheckTimeout() != 0) {
                    return -1;
                }
            } while (!(*gGpuStatusReg & 0x04000000));
        }
        *gGpuStatusReg = 0x04000000;
        *gGpuDataReg = 0x01000000;
        *gGpuDataReg = 0xC0000000;
        *gGpuDataReg = ((s32 *)rect)[0];
        *gGpuDataReg = ((s32 *)rect)[1];
        if (!(*gGpuStatusReg & 0x08000000)) {
            do {
                if (gpuCheckTimeout() != 0) {
                    return -1;
                }
            } while (!(*gGpuStatusReg & 0x08000000));
        }
        remainder--;
        if (remainder != -1) {
            do {
                *(s32 *)out = *gGpuDataReg;
                out += 4;
                remainder -= 1;
            } while (remainder != -1);
        }
        if (blocks != 0) {
            *gGpuStatusReg = 0x04000003;
            *gDma2MadrReg = (s32 *)out;
            bcr = (blocks << 0x10) | 0x10;
            *gDma2BcrReg = bcr;
            *gDma2ChcrReg = 0x01000200;
        }
        return 0;
}
}
