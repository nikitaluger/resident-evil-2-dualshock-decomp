/* identical to func_80091A64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned char u_char;
typedef struct { short x,y,w,h; } RECT;
typedef struct { RECT disp; RECT screen; u_char isinter, isrgb24, pad0, pad1; } DISPENV;
struct Debug91A64 { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char D_800B26BC;
#define info (*(struct Debug91A64 *)&D_800B26BC)
u_long func_80091A1C(DISPENV* env) {
    switch (info.version) {
    case 1:
        return info.reverse ? 0x400 - env->disp.x - env->disp.w : env->disp.x;
    case 2:
        return info.reverse ? 0x400 - env->disp.x - (env->disp.w / 2) : env->disp.x / 2;
    default:
        return env->disp.x;
    }
}
