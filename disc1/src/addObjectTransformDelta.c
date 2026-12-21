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
 * Accumulates six 16-bit motion components: adds the delta vector at +0x164..+0x16E into the running
 * values at +0x158..+0x162, then increments the frame counter at +0x1C. Its sibling
 * updateObjectTransformDelta applies the accumulated values to the sub-object; this one returns 1 to
 * keep running.
 */
s32 addObjectTransformDelta(void *pObj) {
    M2C_FIELD(pObj, u16 *, 0x158) = (u16) (M2C_FIELD(pObj, u16 *, 0x158) + M2C_FIELD(pObj, u16 *, 0x164));
    M2C_FIELD(pObj, u16 *, 0x15A) = (u16) (M2C_FIELD(pObj, u16 *, 0x15A) + M2C_FIELD(pObj, u16 *, 0x166));
    M2C_FIELD(pObj, u16 *, 0x15C) = (u16) (M2C_FIELD(pObj, u16 *, 0x15C) + M2C_FIELD(pObj, u16 *, 0x168));
    M2C_FIELD(pObj, u16 *, 0x15E) = (u16) (M2C_FIELD(pObj, u16 *, 0x15E) + M2C_FIELD(pObj, u16 *, 0x16A));
    M2C_FIELD(pObj, u16 *, 0x160) = (u16) (M2C_FIELD(pObj, u16 *, 0x160) + M2C_FIELD(pObj, u16 *, 0x16C));
    M2C_FIELD(pObj, u16 *, 0x162) = (u16) (M2C_FIELD(pObj, u16 *, 0x162) + M2C_FIELD(pObj, u16 *, 0x16E));
    M2C_FIELD(pObj, s32 *, 0x1C) = (s32) (M2C_FIELD(pObj, s32 *, 0x1C) + 1);
    return 1;
}
