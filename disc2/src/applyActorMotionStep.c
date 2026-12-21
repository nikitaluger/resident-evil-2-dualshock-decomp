/* identical to func_80015350 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK ApplyMatrix(M2C_UNK *, void *, s16 *);    /* extern */
M2C_UNK RotMatrix(s16 *, M2C_UNK *);            /* extern */

/**
 * Rotates the actor's local motion offset by its current facing angles plus the given deltas,
 * then adds the resulting world-space delta to the actor position.
 */
void applyActorMotionStep(void *actor, s32 yawDelta, s32 pitchDelta) {
    s16 rot[4];
    s16 mtx[16];

    rot[0] = 0;
    rot[1] = M2C_FIELD(actor, u16 *, 0x76) + yawDelta;
    rot[2] = M2C_FIELD(actor, u16 *, 0x78) + pitchDelta;
    RotMatrix(rot, &mtx);
    ApplyMatrix(&mtx, actor + 0x144, rot);
    M2C_FIELD(actor, s32 *, 0x38) = (s32) (M2C_FIELD(actor, s32 *, 0x38) + rot[0]);
    M2C_FIELD(actor, s32 *, 0x3C) = (s32) (M2C_FIELD(actor, s32 *, 0x3C) + rot[1]);
    M2C_FIELD(actor, s32 *, 0x40) = (s32) (M2C_FIELD(actor, s32 *, 0x40) + rot[2]);
}
