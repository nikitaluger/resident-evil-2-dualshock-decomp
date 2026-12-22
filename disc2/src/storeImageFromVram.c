/* identical to func_800920AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void beginGpuTimeout(void);
s32 checkGpuTimeoutExpired(void);
extern s16 g_screenWidth;
extern s16 g_screenHeight;
extern volatile s32 *gpuDataPort;
extern volatile s32 *gpuControlPort;
extern volatile s32 **dma2Madr;
extern volatile s32 *dma2Bcr;
extern volatile s32 *gDma2Chcr;

/**
 * Reads a rectangular block of VRAM back into main memory through the GPU data port, using DMA2 for
 * the bulk transfer. The rectangle is clamped to the screen, the GP0 VRAM-to-CPU copy command is
 * issued, and the pixel data is then polled or DMA'd into the destination buffer. Returns 0 on
 * success, -1 on a GPU timeout or an empty rectangle.
 */
s32 storeImageFromVram(void *rect, s32 *dst) {
    s16 w;
    s16 h;
    s16 clampH;
    s16 clampW;
    char *out;
    s32 wordCount;
    s32 temp_s0;
    s32 pixelCount;
    s32 bcr;
    s32 rem;
    s32 blocks;
    s32 hPacked;

    out = (char *)dst;
    beginGpuTimeout();
    w = ((s16 *)rect)[2];
    if (w >= 0) {
        clampW = w;
        if (g_screenWidth < w) {
            clampW = g_screenWidth;
        }
    } else {
        clampW = 0;
    }
    ((s16 *)rect)[2] = clampW;
    h = ((s16 *)rect)[3];
    if (h >= 0) {
        clampH = h;
        if (g_screenHeight < h) {
            clampH = g_screenHeight;
        }
    } else {
        clampH = 0;
    }
    hPacked = clampH << 0x10;
    pixelCount = (((s16 *)rect)[2] * (hPacked >> 0x10)) + 1;
    ((s16 *)rect)[3] = clampH;
    wordCount = pixelCount / 2;

    if (wordCount <= 0) {
        return -1;
    }
    rem = wordCount % 16;
    blocks = wordCount / 16;
    {
        if (!(*gpuControlPort & 0x04000000)) {
            do {
                if (checkGpuTimeoutExpired() != 0) {
                    return -1;
                }
            } while (!(*gpuControlPort & 0x04000000));
        }
        *gpuControlPort = 0x04000000;
        *gpuDataPort = 0x01000000;
        *gpuDataPort = 0xC0000000;
        *gpuDataPort = ((s32 *)rect)[0];
        *gpuDataPort = ((s32 *)rect)[1];
        if (!(*gpuControlPort & 0x08000000)) {
            do {
                if (checkGpuTimeoutExpired() != 0) {
                    return -1;
                }
            } while (!(*gpuControlPort & 0x08000000));
        }
        rem--;
        if (rem != -1) {
            do {
                *(s32 *)out = *gpuDataPort;
                out += 4;
                rem -= 1;
            } while (rem != -1);
        }
        if (blocks != 0) {
            *gpuControlPort = 0x04000003;
            *dma2Madr = (s32 *)out;
            bcr = (blocks << 0x10) | 0x10;
            *dma2Bcr = bcr;
            *gDma2Chcr = 0x01000200;
        }
        return 0;
}
}
