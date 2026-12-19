typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { short x, y, w, h; } RECT;
typedef struct { u_long tag; u_long code[15]; } DR_ENV;
struct Debug91C { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuScreenInfo;
#define info (*(struct Debug91C *)&gGpuScreenInfo)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
extern volatile s32 *gGpuStatusReg;
#define GPU_STATUS gGpuStatusReg
#define CMD_FILL_RECTANGLE_IN_VRAM(color) ((color & 0xFFFFFF) | 0x02000000)
#define CMD_MONOCHROME_RECTANGLE(color) ((color & 0xFFFFFF) | 0x60000000)
extern DR_ENV D_800C3F18;
#define D_800E8640 D_800C3F18
extern s32 func_80092408(s32);
extern s32 func_800923BC(s32 *);
#define _param func_80092408
#define _cwc func_800923BC
/**
 * Queues a GPU rectangle command for a RECT and colour: clamps the rectangle to the screen, then
 * either fills the rectangle in VRAM (when its position and width are 64-pixel aligned) or builds a
 * monochrome rectangle environment packet, and finally submits the packet through the GPU command
 * writer. Always returns 0.
 */
int gpuClearRect(RECT* rect, u32 color) {
    u_long nextAddr;

    rect->w = CLAMP(rect->w, 0, info.w - 1);
    rect->h = CLAMP(rect->h, 0, info.h - 1);
    if (rect->x & 0x3F || rect->w & 0x3F) {
        nextAddr = (u_long)&D_800E8640.code[8];
        D_800E8640.tag = (nextAddr & 0xFFFFFF) | 0x08000000;
        D_800E8640.code[0] = 0xE3000000;
        D_800E8640.code[1] = 0xE4FFFFFF;
        D_800E8640.code[2] = 0xE5000000;
        D_800E8640.code[3] = 0xE6000000;
        D_800E8640.code[4] =
            0xE1000000 | *GPU_STATUS & 0x7FF | (color >> 0x1F) << 10;
        D_800E8640.code[5] = CMD_MONOCHROME_RECTANGLE(color);
        D_800E8640.code[6] = *(s32*)&rect->x;
        D_800E8640.code[7] = *(s32*)&rect->w;
        D_800E8640.code[8] = 0xFFFFFF | 0x03000000;
        D_800E8640.code[9] =
            _param(3) | 0xE3000000;
        D_800E8640.code[10] =
            _param(4) | 0xE4000000;
        D_800E8640.code[11] = _param(5) | 0xE5000000;
    } else {
        D_800E8640.tag = 0xFFFFFF | 0x05000000;
        D_800E8640.code[0] = 0xE6000000;
        D_800E8640.code[1] =
            0xE1000000 | *GPU_STATUS & 0x7FF | (color >> 0x1F) << 10;
        D_800E8640.code[2] = CMD_FILL_RECTANGLE_IN_VRAM(color);
        D_800E8640.code[3] = *(s32*)&rect->x;
        D_800E8640.code[4] = *(s32*)&rect->w;
    }
    _cwc((u_long*)&D_800E8640);
    return 0;
}
