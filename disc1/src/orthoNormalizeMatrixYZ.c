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

M2C_UNK VectorNormal(s32 *, s32 *);                /* extern */
M2C_UNK vectorOuterProduct(s32 *, s32 *, s32 *);         /* extern */

/**
 * Orthonormalises a 3x3 rotation matrix from its Y and Z rows: X = Y×Z and Z = X×Y via the GTE outer
 * product, then every row is normalised and written to the output matrix.
 */
void orthoNormalizeMatrixYZ(void *inMatrix, void *outMatrix) {
    s32 xAxis[3];
    s32 yAxis[3];
    s32 zAxis[3];

    yAxis[0] = (s32) M2C_FIELD(inMatrix, s16 *, 6);
    yAxis[1] = (s32) M2C_FIELD(inMatrix, s16 *, 8);
    yAxis[2] = (s32) M2C_FIELD(inMatrix, s16 *, 0xA);
    zAxis[0] = (s32) M2C_FIELD(inMatrix, s16 *, 0xC);
    zAxis[1] = (s32) M2C_FIELD(inMatrix, s16 *, 0xE);
    zAxis[2] = (s32) M2C_FIELD(inMatrix, s16 *, 0x10);
    vectorOuterProduct(yAxis, zAxis, xAxis);
    vectorOuterProduct(xAxis, yAxis, zAxis);
    VectorNormal(xAxis, xAxis);
    VectorNormal(yAxis, yAxis);
    VectorNormal(zAxis, zAxis);
    M2C_FIELD(outMatrix, s16 *, 0) = (s16) xAxis[0];
    M2C_FIELD(outMatrix, s16 *, 2) = (s16) xAxis[1];
    M2C_FIELD(outMatrix, s16 *, 4) = (s16) xAxis[2];
    M2C_FIELD(outMatrix, s16 *, 6) = (s16) yAxis[0];
    M2C_FIELD(outMatrix, s16 *, 8) = (s16) yAxis[1];
    M2C_FIELD(outMatrix, s16 *, 0xA) = (s16) yAxis[2];
    M2C_FIELD(outMatrix, s16 *, 0xC) = (s16) zAxis[0];
    M2C_FIELD(outMatrix, s16 *, 0xE) = (s16) zAxis[1];
    M2C_FIELD(outMatrix, s16 *, 0x10) = (s16) zAxis[2];
}
