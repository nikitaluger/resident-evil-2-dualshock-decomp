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

M2C_UNK CompM(s32, M2C_UNK *, M2C_UNK *);   /* extern */
M2C_UNK ApplyMatrixSV(M2C_UNK *, void *, s16 *);    /* extern */
M2C_UNK RotMatrix(s16 *, M2C_UNK *);            /* extern */

/**
 * Rotates the object's local speed vector (+0x144) by its facing angles (Cdir_y/Cdir_z at +0x76/+0x78)
 * plus the given offsets, composes that rotation with the parent matrix at +0x80, and adds the result
 * to the object's world position (+0x38/+0x3C/+0x40). Sibling of moveByFacingXZ/moveByFacing3D; this
 * variant honours a parent matrix.
 */
void moveByFacingMatrix(void *self, s32 yawOfs, s32 rollOfs) {
    s16 vec[4];
    s16 rotMtx[16];
    s16 composedMtx[16];

    vec[0] = 0;
    vec[1] = M2C_FIELD(self, u16 *, 0x76) + yawOfs;
    vec[2] = M2C_FIELD(self, u16 *, 0x78) + rollOfs;
    RotMatrix(vec, &rotMtx);
    CompM(M2C_FIELD(self, s32 *, 0x80), &rotMtx, &composedMtx);
    ApplyMatrixSV(&composedMtx, self + 0x144, vec);
    M2C_FIELD(self, s32 *, 0x38) = (s32) (M2C_FIELD(self, s32 *, 0x38) + vec[0]);
    M2C_FIELD(self, s32 *, 0x3C) = (s32) (M2C_FIELD(self, s32 *, 0x3C) + vec[1]);
    M2C_FIELD(self, s32 *, 0x40) = (s32) (M2C_FIELD(self, s32 *, 0x40) + vec[2]);
}


