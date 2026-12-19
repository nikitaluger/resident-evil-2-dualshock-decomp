typedef unsigned long u_long; typedef unsigned char u_char;
typedef struct { short x,y,w,h; } RECT;
typedef struct { RECT disp; RECT screen; u_char isinter, isrgb24, pad0, pad1; } DISPENV;
struct Debug91A64 { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuScreenInfo;
#define info (*(struct Debug91A64 *)&gGpuScreenInfo)
u_long func_80091A64(DISPENV* env) {
    switch (info.version) {
    case 1:
        return info.reverse ? 0x400 - env->disp.x - env->disp.w : env->disp.x;
    case 2:
        return info.reverse ? 0x400 - env->disp.x - (env->disp.w / 2) : env->disp.x / 2;
    default:
        return env->disp.x;
    }
}
