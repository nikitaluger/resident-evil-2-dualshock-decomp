#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
#define CMD_CLEAR_CACHE 0x01000000
#define CMD_COPY_CPU_TO_VRAM 0xA0000000
#define STATUS_READY_TO_RECEIVE_CMD (1 << 26)

extern volatile s32 *gpuDataPort;
extern volatile s32 *gpuControlPort;
extern volatile s32 **dma2Madr;
extern volatile s32 *dma2Bcr;
extern volatile s32 *gDma2Chcr;
extern void beginGpuTimeout(void);
extern s32 checkGpuTimeoutExpired(void);
extern s16 g_screenWidth;
extern s16 g_screenHeight;

#define GPU_DATA gpuDataPort
#define GPU_STATUS gpuControlPort
#define DMA2_MADR dma2Madr
#define DMA2_BCR dma2Bcr
#define DMA2_CHCR gDma2Chcr

/**
 * Uploads a rectangular image from main memory to VRAM. It clamps the
 * rectangle to the screen size, sends the GP0 clear-cache and image-copy
 * commands for the destination, pushes the leading words through the GPU data
 * port and hands the rest of the image to DMA channel 2. Returns 0, or -1 on a
 * bad size or GPU timeout.
 */
int storeImageToVram(RectS16 *rect, u32 *data) {
    int wordCount;
    int dmaBlocks;
    int tailWords;
    int b0Cmd;

    b0Cmd = 0;
    beginGpuTimeout();
    rect->w = CLAMP(rect->w, 0, g_screenWidth);
    rect->h = CLAMP(rect->h, 0, g_screenHeight);
    wordCount = (rect->w * rect->h + 1) / 2;
    if (wordCount <= 0) {
        return -1;
    }
    tailWords = wordCount % 16;
    dmaBlocks = wordCount / 16;
    while (!(*GPU_STATUS & STATUS_READY_TO_RECEIVE_CMD)) {
        if (checkGpuTimeoutExpired()) {
            return -1;
        }
    }

    *GPU_STATUS = STATUS_READY_TO_RECEIVE_CMD;
    *GPU_DATA = CMD_CLEAR_CACHE;
    *GPU_DATA = b0Cmd ? 0xB0000000 : CMD_COPY_CPU_TO_VRAM;
    *GPU_DATA = *(s32 *)&rect->x;
    *GPU_DATA = *(s32 *)&rect->w;

    while (tailWords--) {
        *GPU_DATA = *data++;
    }
    if (dmaBlocks) {
        *GPU_STATUS = 0x04000002;
        *DMA2_MADR = data;
        *DMA2_BCR = dmaBlocks << 16 | 0x10;
        *DMA2_CHCR = 0x01000201;
    }
    return 0;
}
