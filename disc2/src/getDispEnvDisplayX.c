/* identical to func_80091A64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned char u_char;
typedef struct { short x,y,w,h; } RECT;
typedef struct { RECT disp; RECT screen; u_char isinter, isrgb24, pad0, pad1; } DISPENV;
struct Debug91A64 { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char gGpuEnv;
#define info (*(struct Debug91A64 *)&gGpuEnv)
/**
 * Computes the display-environment X origin for PutDispEnv, adjusting for GPU version and
 * reverse-video mode so the value matches the hardware display offset format.
 */
u_long getDispEnvDisplayX(DISPENV* env) {
    switch (info.version) {
    case 1:
        return info.reverse ? 0x400 - env->disp.x - env->disp.w : env->disp.x;
    case 2:
        return info.reverse ? 0x400 - env->disp.x - (env->disp.w / 2) : env->disp.x / 2;
    default:
        return env->disp.x;
    }
}
