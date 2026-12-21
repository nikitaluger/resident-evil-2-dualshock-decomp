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

M2C_UNK normalizeVector(s32 *, s32 *);                /* extern */
M2C_UNK outerProduct12(s32 *, s32 *, s32 *);        /* extern */

/**
 * Orthonormalizes the 3x3 matrix at inMatrix (nine s16 values) and writes the result to outMatrix.
 * The second axis is the cross product of the third and first, the first axis is rebuilt from the
 * second and third, and every axis is normalized.
 */
void orthonormalizeMatrix(void *inMatrix, void *outMatrix) {
    s32 v0[3];
    s32 v1[3];
    s32 v2[3];

    v2[0] = (s32) M2C_FIELD(inMatrix, s16 *, 0xC);
    v2[1] = (s32) M2C_FIELD(inMatrix, s16 *, 0xE);
    v2[2] = (s32) M2C_FIELD(inMatrix, s16 *, 0x10);
    v0[0] = (s32) M2C_FIELD(inMatrix, s16 *, 0);
    v0[1] = (s32) M2C_FIELD(inMatrix, s16 *, 2);
    v0[2] = (s32) M2C_FIELD(inMatrix, s16 *, 4);
    outerProduct12(v2, v0, v1);   /* v1 = v2 x v0 */
    outerProduct12(v1, v2, v0);   /* v0 = v1 x v2 */
    normalizeVector(v0, v0);        /* normalize all three axes */
    normalizeVector(v1, v1);
    normalizeVector(v2, v2);
    M2C_FIELD(outMatrix, s16 *, 0) = (s16) v0[0];
    M2C_FIELD(outMatrix, s16 *, 2) = (s16) v0[1];
    M2C_FIELD(outMatrix, s16 *, 4) = (s16) v0[2];
    M2C_FIELD(outMatrix, s16 *, 6) = (s16) v1[0];
    M2C_FIELD(outMatrix, s16 *, 8) = (s16) v1[1];
    M2C_FIELD(outMatrix, s16 *, 0xA) = (s16) v1[2];
    M2C_FIELD(outMatrix, s16 *, 0xC) = (s16) v2[0];
    M2C_FIELD(outMatrix, s16 *, 0xE) = (s16) v2[1];
    M2C_FIELD(outMatrix, s16 *, 0x10) = (s16) v2[2];
}
