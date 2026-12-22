/* identical to func_80053AC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 gGameStatusFlag;
extern u8 gItemUseFlags;

/**
 * One step of a script task: unless the game is paused (gGameStatusFlag bit 0x20) or an item is being
 * used (gItemUseFlags bit 0x80), it advances the task's step counter and decrements the countdown byte
 * at +8 of the sub-object the task currently points at. Always returns 2.
 */
s32 sceUpdateTaskFlagStep(void *task) {
    void *sub;

    if (!(gGameStatusFlag & 0x20) && !(gItemUseFlags & 0x80)) {
        sub = task + M2C_FIELD(task, s8 *, 2);
        M2C_FIELD(task, s32 *, 0x1C) = (s32) (M2C_FIELD(task, s32 *, 0x1C) + 1);
        M2C_FIELD(sub, u8 *, 8) = (u8) (M2C_FIELD(sub, u8 *, 8) - 1);
    }
    return 2;
}
