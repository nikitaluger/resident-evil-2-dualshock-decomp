/* identical to func_8004C858 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK scaResolveRectPenetration(void *, void *, s32, s32);    /* extern */

/**
 * Computes the smallest X/Z penetration between a collision body and an SCA rectangle,
 * then resolves the body position through scaResolveRectPenetration.
 *
 * The body work stores position/radius fields; the rectangle provides axis-aligned bounds.
 */
void scaResolveRectPenetrationAtPos(void *body, s32 halfZ, void *rect) {
    s16 rectX;
    s16 rectZ;
    s32 bodyX;
    s32 bodyZ;
    s32 penXMax;
    s32 penXMin;
    s32 penZMax;
    s32 penZMin;
    s32 penX;
    s32 penZ;
    u16 halfX;

    rectX = M2C_FIELD(rect, s16 *, 0);
    halfX = M2C_FIELD(body, u16 *, 0x90);
    bodyX = M2C_FIELD(body, s32 *, 0x84);
    penX = ((M2C_FIELD(rect, u16 *, 4) + rectX + halfX) - bodyX) + 1;
    penXMin = ((rectX - halfX) - bodyX) - 1;
    if (-penXMin < penX) {
        penX = penXMin;
    }
    rectZ = M2C_FIELD(rect, s16 *, 2);
    bodyZ = M2C_FIELD(body, s32 *, 0x8C);
    penZ = ((M2C_FIELD(rect, u16 *, 6) + rectZ + halfZ) - bodyZ) + 1;
    penZMin = ((rectZ - halfZ) - bodyZ) - 1;
    if (-penZMin < penZ) {
        penZ = penZMin;
    }
    scaResolveRectPenetration(body, body + 0x118, penX, penZ);
}
