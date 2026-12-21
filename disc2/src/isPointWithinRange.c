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

struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
struct VECTOR {
    s32 vx;
    s32 vy;
    s32 vz;
};
u32 isqrt(s32 arg0);
void ApplyMatrixSV(s32 *arg0, struct SVECTOR *arg1, struct VECTOR *arg2);

s32 isPointWithinRange(s32 *matrix, s32 *target, u32 maxDist, struct SVECTOR *offset) {
    s32 Dz;
    u32 Dist;
    s32 Dx;
    struct SVECTOR Sv;
    struct VECTOR V;

    if (offset == NULL) {
        *(s32 *)&Sv.vx = 0;
        Sv.vz = 0;
    } else {
        *(s32 *)&Sv.vx = *(s32 *)&offset->vx;
        Sv.vz = offset->vz;
    }
    ApplyMatrixSV(matrix, &Sv, &V);
    V.vx += matrix[5];
    V.vy += matrix[6];
    V.vz += matrix[7];
    Dx = V.vx - target[0];
    Dz = V.vz - target[2];
    Dist = isqrt(Dx * Dx + Dz * Dz);
    return Dist < maxDist;
}
