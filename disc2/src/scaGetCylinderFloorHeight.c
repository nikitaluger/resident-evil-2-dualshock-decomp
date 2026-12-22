/* identical to func_8004FB38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vec16;

/* Bio2/prog/SCA.H tagSCA_DATA (0x10 bytes) */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    s32 Floor;
} SData;

s32 isqrt();

/**
 * Computes a cylindrical (circular-arc) floor height for an SCA area.
 * Uses half the area's Z depth as the radius and the actor's Z distance from
 * the area's centerline to form a circle; returns Low_y adjusted by that arc.
 * Used by scaCheckCollision for SCA type case 13.
 */
s32 scaGetCylinderFloorHeight(Vec16 *pPos, s32 Low_y, s32 High_y, SData *pSca) {
    s32 radiusSq;
    s32 dz;
    u32 radius;

    radius = pSca->D >> 1;
    radiusSq = radius * radius;
    dz = (pSca->Z + radius) - pPos->vz;
    return (Low_y - radius) + isqrt(radiusSq - (dz * dz), radiusSq);
}
