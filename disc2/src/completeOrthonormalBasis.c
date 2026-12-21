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
 * Rebuilds an orthonormal 3x3 basis from its second and third axes: reads the s16 xyz triples at
 * offsets 6 and 0xC of inBasis, sets the first axis to their cross product, rebuilds the third axis
 * from the first and second, normalizes all three and writes them to outBasis.
 */
void completeOrthonormalBasis(void *inBasis, void *outBasis) {
    s32 v0[3];
    s32 v1[3];
    s32 v2[3];

    v1[0] = (s32) M2C_FIELD(inBasis, s16 *, 6);
    v1[1] = (s32) M2C_FIELD(inBasis, s16 *, 8);
    v1[2] = (s32) M2C_FIELD(inBasis, s16 *, 0xA);
    v2[0] = (s32) M2C_FIELD(inBasis, s16 *, 0xC);
    v2[1] = (s32) M2C_FIELD(inBasis, s16 *, 0xE);
    v2[2] = (s32) M2C_FIELD(inBasis, s16 *, 0x10);
    outerProduct12(v1, v2, v0);   /* v0 = v1 x v2 */
    outerProduct12(v0, v1, v2);   /* v2 = v0 x v1 */
    normalizeVector(v0, v0);        /* normalize all three axes */
    normalizeVector(v1, v1);
    normalizeVector(v2, v2);
    M2C_FIELD(outBasis, s16 *, 0) = (s16) v0[0];
    M2C_FIELD(outBasis, s16 *, 2) = (s16) v0[1];
    M2C_FIELD(outBasis, s16 *, 4) = (s16) v0[2];
    M2C_FIELD(outBasis, s16 *, 6) = (s16) v1[0];
    M2C_FIELD(outBasis, s16 *, 8) = (s16) v1[1];
    M2C_FIELD(outBasis, s16 *, 0xA) = (s16) v1[2];
    M2C_FIELD(outBasis, s16 *, 0xC) = (s16) v2[0];
    M2C_FIELD(outBasis, s16 *, 0xE) = (s16) v2[1];
    M2C_FIELD(outBasis, s16 *, 0x10) = (s16) v2[2];
}
