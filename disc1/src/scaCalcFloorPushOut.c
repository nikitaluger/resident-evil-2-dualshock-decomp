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

s32 scaGetFloorLowY(void *);
s32 SquareRoot0(s32);
int abs(int);

/* Actor work area fields used by the SCA floor helpers, same layout as the
 * ENEMY_WORK/AT_DATA pair in scaCalcEnemyFloorHeight: Y position at 0x3C and
 * the attack/collision box (X/Y/Z plus widths) at 0x84. */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u8 padC[0xA];
    u16 At_w;
    u8 pad18[2];
    u16 At_h;
    u8 pad1C[2];
    s16 Atw_z;
} AT_DATA;

typedef struct {
    u8 pad0[0x3C];
    s32 Pos_y;
    u8 pad40[0x44];
    AT_DATA Atd[1];
    u8 padA4[0x62];
    u8 nFloor;
    u8 pad107[0x11];
    s16 Sca_old_x;
    s16 Sca_old_z;
} ENEMY_WORK;

/**
 * Slides an actor along an SCA floor edge in the Y-Z plane: half the rect depth
 * is used as a radius around the rect's Z centre and the floor's low Y. When the
 * actor is far from the rect centre its Y is raised proportionally, then it is
 * pushed out to the circle surface (penetrations under 10 units are ignored).
 * Always returns 1, so it can run as an actor update callback.
 */
s32 scaCalcFloorPushOut(ENEMY_WORK *pEm, s32 unused, ScaData *pT_xz) {
    u32 radius;
    s32 yStep;
    s32 dz;
    s32 dy;
    s32 dist;

    radius = pT_xz->D >> 1;
    dist = abs((pT_xz->Z + radius) - pEm->Atd[0].Z);
    if ((s32) (radius >> 1) < dist) {
        yStep = (s32) (((dist * 2) - radius) * 0xA0) / (s32) radius;
        pEm->Pos_y += yStep;
    }
    dz = (pEm->Atd[0].Z + pEm->Atd[0].Atw_z) - (pT_xz->Z + radius);
    dy = pEm->Pos_y - (scaGetFloorLowY(pT_xz) - radius);
    dist = SquareRoot0(dz * dz + dy * dy);
    radius -= dist;
    if (abs((s32) radius) > 10) {
        dist++;
        dz = dz * (s32) radius / dist;
        dy = dy * (s32) radius / dist;
        pEm->Atd[0].Z += dz;
        pEm->Pos_y += dy;
    }
    return 1;
}
