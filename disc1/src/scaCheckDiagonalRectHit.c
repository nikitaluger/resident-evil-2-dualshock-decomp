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

/* Checks whether an actor position collides with a diagonally slanted rectangle: compares a scaled quotient of position/rectangle differences against the rectangle's vertical extent, returning nonzero on a hit. Used by Sca_ck_hit and scaCheckFloor. */ s32 scaCheckDiagonalRectHit(void *actorPos, s32 edgeOff, void *rect) {
    s32 twiceEdge;
    u16 rectField6;

    twiceEdge = edgeOff * 2;
    rectField6 = M2C_FIELD(rect, u16 *, 6);
    return ((s32) ((M2C_FIELD(actorPos, s32 *, 0) - (M2C_FIELD(rect, s16 *, 0) - edgeOff)) * (-(s32) rectField6 - twiceEdge)) / (s32) (M2C_FIELD(rect, u16 *, 4) + twiceEdge)) < (M2C_FIELD(actorPos, s32 *, 8) - (M2C_FIELD(rect, s16 *, 2) + rectField6 + edgeOff));
}
