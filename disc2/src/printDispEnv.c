/* identical to func_8008FE34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK gDispEnvFmtDisp;
extern M2C_UNK gDispEnvFmtScreen;
extern M2C_UNK gDispEnvFmtIsinter;
extern M2C_UNK gDispEnvFmtIsrgb24;
extern M2C_UNK (*g_gpuDebugPrintf)(M2C_UNK *, s16, s16, s16, s32);

/**
 * Debug-prints a DISPENV struct's display and screen rectangles and interlace/RGB24 flags.
 */
void printDispEnv(void *env) {
    g_gpuDebugPrintf(&gDispEnvFmtDisp, M2C_FIELD(env, s16 *, 0), M2C_FIELD(env, s16 *, 2), M2C_FIELD(env, s16 *, 4), (s32) M2C_FIELD(env, s16 *, 6));
    g_gpuDebugPrintf(&gDispEnvFmtScreen, M2C_FIELD(env, s16 *, 8), M2C_FIELD(env, s16 *, 0xA), M2C_FIELD(env, s16 *, 0xC), (s32) M2C_FIELD(env, s16 *, 0xE));
    ((s32 (*)())g_gpuDebugPrintf)(&gDispEnvFmtIsinter, (s16) M2C_FIELD(env, u8 *, 0x10));
    ((s32 (*)())g_gpuDebugPrintf)(&gDispEnvFmtIsrgb24, (s16) M2C_FIELD(env, u8 *, 0x11));
}
