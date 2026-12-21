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

u32 scaResolveRectPenetrationAtPos(s8 *pEm, s32 R, s8 *pScd);

/**
 * Resolves an axis-aligned rectangle collision between an entity box and a collision area: it measures
 * the overlap gaps on X and Z, decides which sides are penetrated, and pushes the entity out along the
 * affected axis (or hands off to the interior resolver when it is enclosed). Returns 1 once resolved,
 * or the interior resolver's result.
 */
u32 scaResolveRectAxisCollision(s8 *pEm, s32 R, s8 *pScd) {
    register s32 Gap_x;
    register s32 Gap_z;
    register u32 Side;
    register s32 Span_x;
    register s32 Span_z;
    register s32 Pos;
    register s32 Dold;

    Gap_x = M2C_FIELD(pEm, s16 *, 0x118) + M2C_FIELD(pEm, u16 *, 0x90) - M2C_FIELD(pScd, s16 *, 0);
    Gap_z = M2C_FIELD(pEm, s16 *, 0x11A) + M2C_FIELD(pEm, u16 *, 0x92) - M2C_FIELD(pScd, s16 *, 2);
    Span_x = M2C_FIELD(pEm, u16 *, 0x90) * 2 + M2C_FIELD(pScd, u16 *, 4);
    Span_z = M2C_FIELD(pEm, u16 *, 0x92) * 2 + M2C_FIELD(pScd, u16 *, 6);

    Side = ((u32)Gap_x >= Span_x) << 1;
    Side |= (u32)Gap_z >= Span_z;

    if (Gap_x == -1 || Gap_x == Span_x + 1) {
        Side = 2;
    }

    if (Gap_z == -1 || Gap_z == M2C_FIELD(pScd, u16 *, 6) + M2C_FIELD(pEm, u16 *, 0x92) * 2 + 1) {
        Side = 1;
    }

    if (Side == 0) {
        return scaResolveRectPenetrationAtPos(pEm, R, pScd);
    }

    if (Side & 2) {
        Dold = M2C_FIELD(pEm, s32 *, 0x84) - M2C_FIELD(pEm, s16 *, 0x118);
        Span_x = M2C_FIELD(pEm, u16 *, 0x90) + (M2C_FIELD(pScd, u16 *, 4) >> 1) + 1;
        Pos = M2C_FIELD(pScd, s16 *, 0) + (M2C_FIELD(pScd, u16 *, 4) >> 1);
        M2C_FIELD(pEm, s32 *, 0x84) = (Dold >= 0) ? Pos - Span_x : Pos + Span_x;
    }
    if (Side & 1) {
        Dold = M2C_FIELD(pEm, s32 *, 0x8C) - M2C_FIELD(pEm, s16 *, 0x11A);
        Span_z = M2C_FIELD(pEm, u16 *, 0x92) + (M2C_FIELD(pScd, u16 *, 6) >> 1) + 1;
        Pos = M2C_FIELD(pScd, s16 *, 2) + (M2C_FIELD(pScd, u16 *, 6) >> 1);
        M2C_FIELD(pEm, s32 *, 0x8C) = (Dold >= 0) ? Pos - Span_z : Pos + Span_z;
    }
    return 1;
}
