/* identical to moveByFacingMatrix in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK ComposeMatrix(s32, M2C_UNK *, M2C_UNK *);   /* extern */
M2C_UNK ApplyMatrix(M2C_UNK *, void *, s16 *);    /* extern */
M2C_UNK RotMatrix(s16 *, M2C_UNK *);            /* extern */

/**
 * Moves the entity's world position by its local offset vector rotated by facing angles plus the given
 * offsets, composed with the entity's base matrix.
 */
void moveByFacingMatrix(void *actor, s32 yawOffset, s32 angleZOffset) {
    s16 rotVec[4];
    s16 rotMtx[16];
    s16 composedMtx[16];

    rotVec[0] = 0;
    rotVec[1] = M2C_FIELD(actor, u16 *, 0x76) + yawOffset;
    rotVec[2] = M2C_FIELD(actor, u16 *, 0x78) + angleZOffset;
    RotMatrix(rotVec, &rotMtx);
    ComposeMatrix(M2C_FIELD(actor, s32 *, 0x80), &rotMtx, &composedMtx);
    ApplyMatrix(&composedMtx, actor + 0x144, rotVec);
    M2C_FIELD(actor, s32 *, 0x38) = (s32) (M2C_FIELD(actor, s32 *, 0x38) + rotVec[0]);
    M2C_FIELD(actor, s32 *, 0x3C) = (s32) (M2C_FIELD(actor, s32 *, 0x3C) + rotVec[1]);
    M2C_FIELD(actor, s32 *, 0x40) = (s32) (M2C_FIELD(actor, s32 *, 0x40) + rotVec[2]);
}


