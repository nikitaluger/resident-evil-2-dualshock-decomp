/* identical to func_800918D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80091804 (matched), with its names changed by decompdecomp */
typedef unsigned long u_long;
typedef unsigned char u_char;
struct Debug91804 { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuEnv;
#define info (*(struct Debug91804 *)&gGpuEnv)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
/* Computes a GPU draw-area command word for the bottom-right corner of a clamped (x, y) screen position, using 12-bit fields for the PSX GPU and 10-bit fields for other hardware. */ u_long makeDrawAreaBottomRight(short x, short y) {
    x = CLAMP(x, 0, info.w - 1);
    y = CLAMP(y, 0, info.h - 1);
    if (info.version == 1 || info.version == 2) {
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    } else {
        return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
    }
}
