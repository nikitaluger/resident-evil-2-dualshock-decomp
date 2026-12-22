/* identical to func_80057FD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK fadeAdjust(u8, s16, M2C_UNK, M2C_UNK);   /* extern */

/* SCE script command that applies a fade: reads the 4-byte command word at the task's script cursor (level byte + 16-bit colour), passes them to fadeAdjust, then advances the cursor past the command and returns 1. */ s32 sceExecFadeCommand(void *task) {
    void *fadeCmd;

    fadeCmd = M2C_FIELD(task, M2C_UNK **, 0x1C);
    fadeAdjust(M2C_FIELD(fadeCmd, u8 *, 1), M2C_FIELD(fadeCmd, s16 *, 2), 0, 0);
    { void *__fence_temp_s0; do { __fence_temp_s0 = fadeCmd; } while (0); M2C_FIELD(task, M2C_UNK **, 0x1C) = (void *) (__fence_temp_s0 + 4); }
    return 1;
}
