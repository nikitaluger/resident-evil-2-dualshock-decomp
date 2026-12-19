typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { short x, y, w, h; } RECT;
struct Debug91E { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuScreenInfo;
#define info (*(struct Debug91E *)&gGpuScreenInfo)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
#define CMD_CLEAR_CACHE 0x01000000
#define CMD_COPY_CPU_TO_VRAM 0xA0000000
#define STATUS_READY_TO_RECEIVE_CMD (1 << 26)
extern volatile s32 *gGpuDataReg;
extern volatile s32 *gGpuStatusReg;
extern volatile s32 **gDma2MadrReg;
extern volatile s32 *gDma2BcrReg;
extern volatile s32 *gDma2ChcrReg;
extern void gpuResetTimeout(void);
extern s32 gpuCheckTimeout(void);
#define GPU_DATA gGpuDataReg
#define GPU_STATUS gGpuStatusReg
#define DMA2_MADR gDma2MadrReg
#define DMA2_BCR gDma2BcrReg
#define DMA2_CHCR gDma2ChcrReg
#define set_alarm gpuResetTimeout
#define get_alarm gpuCheckTimeout
/**
 * Uploads a rectangular image from main memory into GPU VRAM (the low-level PSX LoadImage). It clamps
 * the rectangle to the current screen size, waits for the GPU to accept commands, sends the
 * CPU-to-VRAM copy command with the rectangle, then streams the payload: the remainder words through
 * GPUDATA and the rest by DMA2. Returns 0 on success, or -1 when the size is invalid or the GPU times
 * out.
 */
int gpuLoadImage(RECT* rect, u_long* src) {
    int wordCount;
    int blockCount;
    int remainder;
    int transferMode;

    transferMode = 0;
    set_alarm();
    rect->w = CLAMP(rect->w, 0, info.w);
    rect->h = CLAMP(rect->h, 0, info.h);
    wordCount = (rect->w * rect->h + 1) / 2;
    if (wordCount <= 0) {
        return -1;
    }
    remainder = wordCount % 16;
    blockCount = wordCount / 16;
    while (!(*GPU_STATUS & STATUS_READY_TO_RECEIVE_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }

    *GPU_STATUS = STATUS_READY_TO_RECEIVE_CMD;
    *GPU_DATA = CMD_CLEAR_CACHE;
    *GPU_DATA = transferMode ? 0xB0000000 : CMD_COPY_CPU_TO_VRAM;
    *GPU_DATA = *(s32*)&rect->x;
    *GPU_DATA = *(s32*)&rect->w;

    while (remainder--) {
        *GPU_DATA = *src++;
    }
    if (blockCount) {
        *GPU_STATUS = 0x04000002;
        *DMA2_MADR = src;
        *DMA2_BCR = blockCount << 16 | 0x10;
        *DMA2_CHCR = 0x01000201;
    }
    return 0;
}
