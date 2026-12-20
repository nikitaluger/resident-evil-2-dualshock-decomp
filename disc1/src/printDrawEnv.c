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

extern M2C_UNK gFmtDrawEnvTpage;
extern M2C_UNK gFmtDrawEnvClip;
extern M2C_UNK gFmtDrawEnvOfs;
extern M2C_UNK gFmtDrawEnvTw;
extern M2C_UNK gFmtDrawEnvDtd;
extern M2C_UNK gFmtDrawEnvDfe;
extern M2C_UNK (*gGpuPrintf)(M2C_UNK *, s16, s16, s16, s32);

/**
 * Prints a DRAWENV through gGpuPrintf: the clip rectangle, drawing offset, texture window, dtd/dfe
 * flags and the decoded texture-page fields. It is a debug dump of the current drawing environment.
 */
void printDrawEnv(void *pDrawEnv) {
    u32 tpage;

    gGpuPrintf(&gFmtDrawEnvClip, M2C_FIELD(pDrawEnv, s16 *, 0), M2C_FIELD(pDrawEnv, s16 *, 2), M2C_FIELD(pDrawEnv, s16 *, 4), (s32) M2C_FIELD(pDrawEnv, s16 *, 6));
    ((s32 (*)())gGpuPrintf)(&gFmtDrawEnvOfs, M2C_FIELD(pDrawEnv, s16 *, 8), M2C_FIELD(pDrawEnv, s16 *, 0xA));
    gGpuPrintf(&gFmtDrawEnvTw, M2C_FIELD(pDrawEnv, s16 *, 0xC), M2C_FIELD(pDrawEnv, s16 *, 0xE), M2C_FIELD(pDrawEnv, s16 *, 0x10), (s32) M2C_FIELD(pDrawEnv, s16 *, 0x12));
    ((s32 (*)())gGpuPrintf)(&gFmtDrawEnvDtd, (s16) M2C_FIELD(pDrawEnv, u8 *, 0x16));
    ((s32 (*)())gGpuPrintf)(&gFmtDrawEnvDfe, (s16) M2C_FIELD(pDrawEnv, u8 *, 0x17));
    tpage = M2C_FIELD(pDrawEnv, u16 *, 0x14);
    gGpuPrintf(&gFmtDrawEnvTpage, (tpage >> 7) & 3, (tpage >> 5) & 3, (tpage << 6) & 0x7C0, ((tpage * 0x10) & 0x100) + ((tpage >> 2) & 0x200));
}
