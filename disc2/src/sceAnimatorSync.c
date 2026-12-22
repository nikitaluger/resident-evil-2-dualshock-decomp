/* identical to func_80055B2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Advances a scenario animator by one frame: adds six per-frame deltas to the animator's current
 * values and increments its frame counter. Returns 1 to indicate the animation is still active.
 */
s32 sceAnimatorSync(void *animator) {
    M2C_FIELD(animator, u16 *, 0x158) = (u16) (M2C_FIELD(animator, u16 *, 0x158) + M2C_FIELD(animator, u16 *, 0x164));
    M2C_FIELD(animator, u16 *, 0x15A) = (u16) (M2C_FIELD(animator, u16 *, 0x15A) + M2C_FIELD(animator, u16 *, 0x166));
    M2C_FIELD(animator, u16 *, 0x15C) = (u16) (M2C_FIELD(animator, u16 *, 0x15C) + M2C_FIELD(animator, u16 *, 0x168));
    M2C_FIELD(animator, u16 *, 0x15E) = (u16) (M2C_FIELD(animator, u16 *, 0x15E) + M2C_FIELD(animator, u16 *, 0x16A));
    M2C_FIELD(animator, u16 *, 0x160) = (u16) (M2C_FIELD(animator, u16 *, 0x160) + M2C_FIELD(animator, u16 *, 0x16C));
    M2C_FIELD(animator, u16 *, 0x162) = (u16) (M2C_FIELD(animator, u16 *, 0x162) + M2C_FIELD(animator, u16 *, 0x16E));
    M2C_FIELD(animator, s32 *, 0x1C) = (s32) (M2C_FIELD(animator, s32 *, 0x1C) + 1);
    return 1;
}
