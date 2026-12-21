/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/* 16-bit rectangle as used by a PSX DISPENV. */
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

/* PSX DISPENV: display and drawing-screen rectangles plus the interlace and
 * 24-bit colour flags. */
typedef struct {
    Rect16 disp;
    Rect16 screen;
    u8 isinter;
    u8 isrgb24;
} Dispenv;

extern M2C_UNK gDispRectFmt;
extern M2C_UNK gScreenRectFmt;
extern M2C_UNK gIsInterFmt;
extern M2C_UNK gIsRgb24Fmt;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s16, s16, s16, s32);

/**
 * Debug-prints a DISPENV through the GPU printf hook: the display and screen
 * rectangles followed by the interlace and 24-bit colour flags.
 */
void printDispEnv(Dispenv *pEnv) {
    gGpuPrintf(&gDispRectFmt, pEnv->disp.x, pEnv->disp.y, pEnv->disp.w, (s32) pEnv->disp.h);
    gGpuPrintf(&gScreenRectFmt, pEnv->screen.x, pEnv->screen.y, pEnv->screen.w, (s32) pEnv->screen.h);
    ((s32 (*)())gGpuPrintf)(&gIsInterFmt, (s16) pEnv->isinter);
    ((s32 (*)())gGpuPrintf)(&gIsRgb24Fmt, (s16) pEnv->isrgb24);
}
