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

extern s16 gRotMatrixTemp[];
extern s32 gRotMatrixBuf[];
void RotMatrix(s16 *arg0, s32 *arg1);
void ApplyMatrixSV(s32 *arg0, s32 *arg1, s32 *arg2);

/**
 * Builds a Y-axis rotation matrix from dir and applies it to vector p,
 * storing the result in q. Used by move/camera routines to rotate vectors
 * by an angle.
 */
void Rot_vector(s16 dir, s32 *p, s32 *q) {
    register s16 *pVy;
    register s32 *pMat;

    pVy = &gRotMatrixTemp[0];
    *pVy = dir;
    pMat = gRotMatrixBuf;
    RotMatrix(pVy - 1, pMat);
    ApplyMatrixSV(pMat, p, q);
}
