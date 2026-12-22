/* identical to func_8008FD20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern M2C_UNK gSpriteEnvFmtTpage;
extern M2C_UNK gSpriteEnvFmtClip;
extern M2C_UNK gSpriteEnvFmtOfs;
extern M2C_UNK gSpriteEnvFmtTw;
extern M2C_UNK gSpriteEnvFmtDtd;
extern M2C_UNK gSpriteEnvFmtDfe;
extern M2C_UNK (*g_gpuDebugPrintf)(M2C_UNK *, s16, s16, s16, s32);

/* Debug-prints a sprite environment struct: clip rectangle, offsets, texture window, dither/draw flags and display state. */ void printSpriteEnv(void *env) {
    u32 disp;

    g_gpuDebugPrintf(&gSpriteEnvFmtClip, M2C_FIELD(env, s16 *, 0), M2C_FIELD(env, s16 *, 2), M2C_FIELD(env, s16 *, 4), (s32) M2C_FIELD(env, s16 *, 6));
    ((s32 (*)())g_gpuDebugPrintf)(&gSpriteEnvFmtOfs, M2C_FIELD(env, s16 *, 8), M2C_FIELD(env, s16 *, 0xA));
    g_gpuDebugPrintf(&gSpriteEnvFmtTw, M2C_FIELD(env, s16 *, 0xC), M2C_FIELD(env, s16 *, 0xE), M2C_FIELD(env, s16 *, 0x10), (s32) M2C_FIELD(env, s16 *, 0x12));
    ((s32 (*)())g_gpuDebugPrintf)(&gSpriteEnvFmtDtd, (s16) M2C_FIELD(env, u8 *, 0x16));
    ((s32 (*)())g_gpuDebugPrintf)(&gSpriteEnvFmtDfe, (s16) M2C_FIELD(env, u8 *, 0x17));
    disp = M2C_FIELD(env, u16 *, 0x14);
    g_gpuDebugPrintf(&gSpriteEnvFmtTpage, (disp >> 7) & 3, (disp >> 5) & 3, (disp << 6) & 0x7C0, ((disp * 0x10) & 0x100) + ((disp >> 2) & 0x200));
}
