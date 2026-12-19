/* identical to func_80091C14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { short x, y, w, h; } RECT;
typedef struct { u_long tag; u_long code[15]; } DR_ENV;
struct Debug91C { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char D_800B26BC;
#define info (*(struct Debug91C *)&D_800B26BC)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
extern volatile s32 *D_800B2790;
#define GPU_STATUS D_800B2790
#define CMD_FILL_RECTANGLE_IN_VRAM(color) ((color & 0xFFFFFF) | 0x02000000)
#define CMD_MONOCHROME_RECTANGLE(color) ((color & 0xFFFFFF) | 0x60000000)
extern DR_ENV D_800C3ED0;
#define D_800E8640 D_800C3ED0
extern s32 func_800923C0(s32);
extern s32 func_80092374(s32 *);
#define _param func_800923C0
#define _cwc func_80092374
int func_80091BCC(RECT* rect, u32 color) {
    u_long ptr;

    rect->w = CLAMP(rect->w, 0, info.w - 1);
    rect->h = CLAMP(rect->h, 0, info.h - 1);
    if (rect->x & 0x3F || rect->w & 0x3F) {
        ptr = (u_long)&D_800E8640.code[8];
        D_800E8640.tag = (ptr & 0xFFFFFF) | 0x08000000;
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
