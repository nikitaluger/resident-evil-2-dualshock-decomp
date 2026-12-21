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

/** Point-in-quad hit test for the cut records: projects a point and the four Xz corners
    of the cut onto the X/Z plane and checks the point against the edges from two
    diagonal corners. Returns 1 when the point is inside the quad, 0 otherwise. */
u32 Hit_ck_point4(HitPointXz *pos, CutXzQuad *cut) {
    s32 x;
    s32 z;
    s32 ax;
    s32 az;
    s32 bx;
    s32 bz;
    s32 ox;
    s32 oz;

    ox = cut->Xz[0][0];
    oz = cut->Xz[0][1];
    x = pos->vx - ox;
    z = pos->vz - oz;
    ax = cut->Xz[1][0] - ox;
    az = cut->Xz[1][1] - oz;
    bx = cut->Xz[3][0] - ox;
    bz = cut->Xz[3][1] - oz;
    if (ax * z > az * x || bx * z < bz * x) {
        return 0;
    }
    x -= cut->Xz[2][0] - ox;
    z -= cut->Xz[2][1] - oz;
    ax -= cut->Xz[2][0] - ox;
    az -= cut->Xz[2][1] - oz;
    bx -= cut->Xz[2][0] - ox;
    bz -= cut->Xz[2][1] - oz;
    if (ax * z < az * x || bx * z > bz * x) {
        return 0;
    }
    return 1;
}
