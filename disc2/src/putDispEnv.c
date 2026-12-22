/* identical to func_80090C6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { short x, y, w, h; } RECT;
#define O_TAG u_long tag
typedef struct { O_TAG; u_long code[15]; } DR_ENV;
typedef struct { RECT clip; short ofs[2]; RECT tw; u_short tpage; u_char dtd; u_char dfe; u_char isbg; u_char r0, g0, b0; DR_ENV dr_env; } DRAWENV;
typedef struct { RECT disp; RECT screen; u_char isinter; u_char isrgb24; u_char pad0; u_char pad1; } DISPENV;
struct Debug { u_char version; u_char D_800B8929; u_char level; u_char reverse; short w; short h; u8 unk8[4]; void (*drawSyncCb)(); DRAWENV draw; DISPENV disp; };
extern struct Debug gGpuEnv;
#define info gGpuEnv
typedef struct { const char* ver; int (*addque)(void*, u_long, u_long); int (*addque2)(void*, u_long, int, u_long); int (*clr)(RECT*, u32); void (*ctl)(unsigned int); int (*cwb)(u32*, s32); void (*cwc)(u_long*); int (*drs)(RECT*, u_long*); int (*dws)(RECT*, u_long*); int (*exeque)(void); int (*getctl)(int); int (*otc)(void*, s32); int (*param)(int); int (*reset)(int); u_long (*status)(void); int (*sync)(int); } GpuVtable;
extern GpuVtable *gGpuJumpTable;
#define gpu gGpuJumpTable
extern s32 (*g_gpuDebugPrintf)();
extern char D_8001265C[];
extern s32 getVideoMode(void);
extern u_long getDispEnvDisplayX(DISPENV*);
extern void biosMemcpy(void*, void*, int);
#define GPU_printf g_gpuDebugPrintf
#define GetVideoMode getVideoMode
#define get_dx getDispEnvDisplayX
#define MODE_PAL 1
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
#define RECT_EQ(r1, r2) (((volatile RECT*)r1)->x == r2.x && ((volatile RECT*)r1)->y == r2.y && ((volatile RECT*)r1)->w == r2.w && ((volatile RECT*)r1)->h == r2.h)
/**
 * Psy-Q PutDispEnv. Programs the GPU display area and display mode from a DISPENV, clamping the
 * drawing area and timing ranges to what the hardware accepts, prints the environment when the debug
 * level is high, and records it as the current display environment. Returns the environment passed in.
 */
DISPENV* putDispEnv(DISPENV* env) {
    s32 h_start, h_end;
    s32 v_start, v_end;
    s32 mode;

    mode = 0x08000000;
    if (info.level >= 2) {
        GPU_printf(D_8001265C, env);
    }
    gpu->ctl(
        info.version == 1 || info.version == 2
            ? ((env->disp.y & 0xFFF) << 12) | (get_dx(env) & 0xFFF) | 0x05000000
            : ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF) |
                  0x05000000);
    if (!RECT_EQ(&info.disp.screen, env->screen)) {
        env->pad0 = GetVideoMode();
        h_start = env->screen.x * 10 + 0x260;
        v_start = env->screen.y + (env->pad0 ? 0x13 : 0x10);
        h_end = h_start + (env->screen.w ? env->screen.w * 10 : 2560);
        v_end = v_start + (env->screen.h ? env->screen.h : 240);
        h_start = CLAMP(h_start, 500, 3290);
        h_end = CLAMP(h_end, h_start + 0x50, 3290);
        v_start = CLAMP(v_start, 0x10, (env->pad0 ? 310 : 256));
        v_end = CLAMP(v_end, v_start + 2, (env->pad0 ? 312 : 258));
        gpu->ctl(
            ((h_end & 0xFFF) << 12) | 0x06000000 | (h_start & 0xFFF));
        gpu->ctl(
            ((v_end & 0x3FF) << 10) | 0x07000000 | (v_start & 0x3FF));
    }
    if (*(int*)&info.disp.isinter != *(int*)&env->isinter ||
        !RECT_EQ(&info.disp.disp, env->disp)) {
        env->pad0 = GetVideoMode();
        if (env->pad0 == MODE_PAL) {
            mode |= 0x8;
        }
        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (info.reverse) {
            mode |= 0x80;
        }
        if (env->disp.w <= 280) {
        } else if (env->disp.w <= 352) {
            mode |= 1;
        } else if (env->disp.w <= 400) {
            mode |= 0x40;
        } else if (env->disp.w <= 560) {
            mode |= 2;
        } else {
            mode |= 3;
        }
        if (env->disp.h <= (!env->pad0 ? 256 : 288)) {
        } else {
            mode |= 0x24;
        }
        gpu->ctl(mode);
    }
    biosMemcpy((void*)&info.disp, (void*)env, sizeof(DISPENV));
    return env;
}
