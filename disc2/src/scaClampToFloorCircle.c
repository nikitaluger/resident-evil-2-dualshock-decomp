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

s32 scaGetLowestFloorY(void *);
s32 isqrt(s32);
int abs(int);

/** Keeps an actor on the boundary of a round floor area.  The area gives a
 *  centre X (its X plus half its width) and a radius (half its width); the
 *  actor is first pushed along one axis when it strays too far from that
 *  centre, then projected onto the circle of that radius around the area's
 *  centre at floor height.  Always returns 1. */
s32 scaClampToFloorCircle(void *actor, s32 R, void *area) {
    u32 radius;
    s32 correction;
    s32 dz;
    s32 dy;
    s32 dist;

    (void) R;
    radius = M2C_FIELD(area, u16 *, 6) >> 1;
    dist = abs((M2C_FIELD(area, s16 *, 2) + radius) - M2C_FIELD(actor, s32 *, 0x8C));
    if ((s32) (radius >> 1) < dist) {
        correction = (s32) (((dist * 2) - radius) * 0xA0) / (s32) radius;
        M2C_FIELD(actor, s32 *, 0x3C) += correction;
    }
    dz = (M2C_FIELD(actor, s32 *, 0x8C) + M2C_FIELD(actor, s16 *, 0xA2)) - (M2C_FIELD(area, s16 *, 2) + radius);
    dy = M2C_FIELD(actor, s32 *, 0x3C) - (scaGetLowestFloorY(area) - radius);
    dist = isqrt(dz * dz + dy * dy);
    radius -= dist;
    if (abs((s32) radius) > 10) {
        dist++;
        dz = dz * (s32) radius / dist;
        dy = dy * (s32) radius / dist;
        M2C_FIELD(actor, s32 *, 0x8C) += dz;
        M2C_FIELD(actor, s32 *, 0x3C) += dy;
    }
    return 1;
}
