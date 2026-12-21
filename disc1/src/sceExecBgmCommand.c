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

M2C_UNK bgmControl(s32);                         /* extern */

/* Scene command handler: reads a packed BGM control code from the command stream (5 bytes starting at cmd+0x1C), dispatches it to bgmControl, then advances the stream pointer by 6. Returns 1. */ s32 sceExecBgmCommand(void *cmd) {
    void *pStream;

    pStream = M2C_FIELD(cmd, M2C_UNK **, 0x1C);
    bgmControl((M2C_FIELD(pStream, u8 *, 1) << 0x1C) | (M2C_FIELD(pStream, u8 *, 2) << 0x18) | (M2C_FIELD(pStream, u8 *, 3) << 0x10) | (M2C_FIELD(pStream, u8 *, 4) << 8) | M2C_FIELD(pStream, u8 *, 5));
    M2C_FIELD(cmd, M2C_UNK **, 0x1C) = (void *) (pStream + 6);
    return 1;
}
