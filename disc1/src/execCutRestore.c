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

void changeCut(u16); /* matched callee */
extern s32 gGameStatusFlags[];
extern u8 gPrevCutNo;

/**
 * Restores the camera cut saved by the last changeCut, marks the cut change as finished in
 * gGameStatusFlags and advances the script data pointer past the one-byte command. Returns 1 so the next
 * command is dispatched immediately.
 */
s32 execCutRestore(void *pSce) {
    changeCut((u16) gPrevCutNo);
    gGameStatusFlags[0] = (gGameStatusFlags[0] | 0x100000) & ~0x100;
    M2C_FIELD(pSce, s32 *, 0x1C) = (s32) (M2C_FIELD(pSce, s32 *, 0x1C) + 1);
    return 1;
}
