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

/**
 * Classifies a point against an SCA collision rectangle using the rectangle's
 * two diagonals. Returns which side the point falls on: 0 = +X edge,
 * 1 = -Z edge, 2 = -X edge, 3 = +Z edge. scaClipPointToRect uses the same
 * classification to push a position out of the rectangle.
 */
s32 scaGetRectEdge(HitPointXz *pPos, ScaRect *pT_xz) {
    s32 slope;
    s32 edge;

    slope = (s32) (pT_xz->unk_06 * (pPos->vx - pT_xz->unk_00)) / (s32) pT_xz->unk_04;
    edge = 0;
    if (slope < (pPos->vz - pT_xz->unk_02)) {
        edge = 2;
        if (-slope < (pPos->vz - (pT_xz->unk_02 + pT_xz->unk_06))) {
            edge = 3;
        }
    } else if (-slope > (pPos->vz - (pT_xz->unk_02 + pT_xz->unk_06))) {
        edge = 1;
    }
    return edge;
}
