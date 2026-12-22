/* Debug screen-info block at gGpuEnv: w/h are g_screenWidth/g_screenHeight. */
typedef struct DebugScreenInfo {
    u8 version;
    u8 b1;
    u8 level;
    u8 reverse;
    s16 w;
    s16 h;
} DebugScreenInfo;

extern u8 gGpuEnv;
extern volatile s32 *gpuControlPort;
extern GpuPacket g_gpuPacket;
extern s32 gpuReadParam(s32 index);
extern void gpuSendPacket(GpuPacket *pPacket);

#define g_screenInfo (*(DebugScreenInfo *)&gGpuEnv)
#define GPU_STATUS gpuControlPort
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
#define CMD_FILL_RECTANGLE_IN_VRAM(color) ((color & 0xFFFFFF) | 0x02000000)
#define CMD_MONOCHROME_RECTANGLE(color) ((color & 0xFFFFFF) | 0x60000000)

/**
 * Draws a solid rectangle clamped to the screen. A 64-pixel aligned rectangle
 * becomes a fast VRAM fill; otherwise it is drawn as a monochrome rectangle
 * after restoring the texture window and drawing area. The GPU packet is built
 * in g_gpuPacket and sent by DMA. Always returns 0.
 */
s32 drawSolidRect(RectS16 *pRect, u32 color) {
    u32 nextTag;

    pRect->w = CLAMP(pRect->w, 0, g_screenInfo.w - 1);
    pRect->h = CLAMP(pRect->h, 0, g_screenInfo.h - 1);
    if (pRect->x & 0x3F || pRect->w & 0x3F) {
        nextTag = (u32)&g_gpuPacket.code[8];
        g_gpuPacket.tag = (nextTag & 0xFFFFFF) | 0x08000000;
        g_gpuPacket.code[0] = 0xE3000000;
        g_gpuPacket.code[1] = 0xE4FFFFFF;
        g_gpuPacket.code[2] = 0xE5000000;
        g_gpuPacket.code[3] = 0xE6000000;
        g_gpuPacket.code[4] =
            0xE1000000 | *GPU_STATUS & 0x7FF | (color >> 0x1F) << 10;
        g_gpuPacket.code[5] = CMD_MONOCHROME_RECTANGLE(color);
        g_gpuPacket.code[6] = *(s32*)&pRect->x;
        g_gpuPacket.code[7] = *(s32*)&pRect->w;
        g_gpuPacket.code[8] = 0xFFFFFF | 0x03000000;
        g_gpuPacket.code[9] =
            gpuReadParam(3) | 0xE3000000;
        g_gpuPacket.code[10] =
            gpuReadParam(4) | 0xE4000000;
        g_gpuPacket.code[11] = gpuReadParam(5) | 0xE5000000;
    } else {
        g_gpuPacket.tag = 0xFFFFFF | 0x05000000;
        g_gpuPacket.code[0] = 0xE6000000;
        g_gpuPacket.code[1] =
            0xE1000000 | *GPU_STATUS & 0x7FF | (color >> 0x1F) << 10;
        g_gpuPacket.code[2] = CMD_FILL_RECTANGLE_IN_VRAM(color);
        g_gpuPacket.code[3] = *(s32*)&pRect->x;
        g_gpuPacket.code[4] = *(s32*)&pRect->w;
    }
    gpuSendPacket(&g_gpuPacket);
    return 0;
}
