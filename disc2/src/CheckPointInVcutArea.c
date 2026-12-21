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

typedef struct {
    s32 x;      /* 0x00 */
    s32 pad04;  /* 0x04: not used by the v-cut test */
    s32 z;      /* 0x08 */
} PositionXZ;

/**
 * Point-in-quad test for a v-cut trigger area: returns 1 when (x, z) lies inside
 * the four-corner quad of the VcutEntry, 0 otherwise.  The point is taken
 * relative to corner 0 and checked against the edges to corners 1 and 3; the
 * same check is then repeated relative to corner 2 (the opposite corner), which
 * together put the point on the same side of all four edges.
 */
u32 CheckPointInVcutArea(PositionXZ *p, VcutEntry *cp) {
    s32 px;
    s32 pz;
    s32 v1x;
    s32 v1z;
    s32 v3x;
    s32 v3z;
    s32 ox;
    s32 oz;

    ox = cp->x0;
    oz = cp->z0;
    px = p->x - ox;
    pz = p->z - oz;
    v1x = cp->x1 - ox;
    v1z = cp->z1 - oz;
    v3x = cp->x3 - ox;
    v3z = cp->z3 - oz;
    if (v1x * pz > v1z * px || v3x * pz < v3z * px) {
        return 0;
    }
    px -= cp->x2 - ox;
    pz -= cp->z2 - oz;
    v1x -= cp->x2 - ox;
    v1z -= cp->z2 - oz;
    v3x -= cp->x2 - ox;
    v3z -= cp->z2 - oz;
    if (v1x * pz < v1z * px || v3x * pz > v3z * px) {
        return 0;
    }
    return 1;
}
