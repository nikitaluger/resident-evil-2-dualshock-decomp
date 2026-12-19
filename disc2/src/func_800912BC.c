/* identical to func_80091304 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80091764(s32 arg0, s32 arg1, s32 arg2);
typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { short x, y, w, h; } RECT;
#define O_TAG u_long tag
typedef struct { O_TAG; u_long code[15]; } DR_ENV;
typedef struct {
    RECT clip;
    short ofs[2];
    RECT tw;
    u_short tpage;
    u_char dtd;
    u_char dfe;
    u_char isbg;
    u_char r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;
typedef struct { unsigned addr : 24; unsigned len : 8; u_char r0, g0, b0, code; } P_TAG;
#define setlen(p, _len) (((P_TAG*)(p))->len = (u_char)(_len))
struct Debug913 { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char D_800B26BC;
#define info (*(struct Debug913 *)&D_800B26BC)
extern s32 func_800917BC(s16, s16);
extern s32 func_80091888(s16, s16);
extern s32 func_80091954(s32, s32);
extern s32 func_80091764(s32, s32, s32);
extern s32 func_80091998(u8 *);
void func_800912BC(DR_ENV* dr_env, DRAWENV* env) {
#define PUSH_CODE ((u_long*)(&dr->code[-1]))[len++]
    DR_ENV* dr;
    int len;
    RECT rect;
    u16 w, h;
    len = 1;
    dr = dr_env;
    PUSH_CODE = func_800917BC(env->clip.x, env->clip.y);
    PUSH_CODE =
        func_80091888(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    PUSH_CODE = func_80091954(env->ofs[0], env->ofs[1]);
    PUSH_CODE = func_80091764(env->dfe, env->dtd, env->tpage);
    PUSH_CODE = func_80091998((u8 *)&env->tw);
    PUSH_CODE = 0xE6000000;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        if (rect.w >= 0) {
            if (info.w - 1 < rect.w) {
                w = info.w - 1;
            } else {
                w = rect.w;
            }
        } else {
            w = 0;
        }
        rect.w = w;
        if (rect.h >= 0) {
            if (info.h - 1 < rect.h) {
                h = info.h - 1;
            } else {
                h = rect.h;
            }
        } else {
            h = 0;
        }
        rect.h = h;
        rect.x -= env->ofs[0];
        rect.y -= env->ofs[1];
        PUSH_CODE = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        PUSH_CODE = *(u32*)&rect.x;
        PUSH_CODE = *(u32*)&rect.w;
        rect.x += env->ofs[0];
        rect.y += env->ofs[1];
    }
    setlen(dr, len - 1);
#undef PUSH_CODE
}
