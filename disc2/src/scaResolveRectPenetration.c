/* identical to func_8004CA68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 abs(s32 arg0);

/**
 * Resolves the penetration of an entity box into a collision rectangle by shifting the entity along
 * the least-overlapping axis. The sign of each position offset picks the push direction, oversized
 * pushes revert the entity to its recorded position, and it always returns 1.
 */
u32 scaResolveRectPenetration(s8 *pEm, s8 *pOld, s32 X, s32 Z) {
    volatile s32 Rsv[2];
    s32 entityX;
    s32 entityZ;
    u32 mode;

    (void)pOld;
    (void)Rsv;
    mode = (u32)(X ^ (M2C_FIELD(pEm, s32 *, 0x84) - M2C_FIELD(pEm, s16 *, 0x118))) >> 31;
    mode |= ((u32)(Z ^ (M2C_FIELD(pEm, s32 *, 0x8C) - M2C_FIELD(pEm, s16 *, 0x11A))) >> 30) & 2;
    entityX = M2C_FIELD(pEm, s32 *, 0x84);
    entityZ = M2C_FIELD(pEm, s32 *, 0x8C);

    switch (mode) {
    case 1:
        if (abs(X) < 0x191) {
            M2C_FIELD(pEm, s32 *, 0x84) = entityX + X;
            return 1;
        }
        break;
    case 2:
        if (abs(Z) < 0x191) {
            M2C_FIELD(pEm, s32 *, 0x8C) = entityZ + Z;
            return 1;
        }
        break;
    case 3:
        break;
    default:
        goto Agree;
    }

    if (abs(X) < abs(Z)) {
        if (abs(X) >= 0x321) {
            goto Revert;
        }
        M2C_FIELD(pEm, s32 *, 0x84) += X;
    } else {
        if (abs(Z) >= 0x321) {
            goto Revert;
        }
        M2C_FIELD(pEm, s32 *, 0x8C) += Z;
    }
    return 1;

Agree:
    if (abs(X) < abs(Z)) {
        M2C_FIELD(pEm, s32 *, 0x84) += X;
    } else {
        M2C_FIELD(pEm, s32 *, 0x8C) += Z;
    }
    return 1;

Revert:
    M2C_FIELD(pEm, s32 *, 0x84) = M2C_FIELD(pEm, s16 *, 0x118);
    M2C_FIELD(pEm, s32 *, 0x8C) = M2C_FIELD(pEm, s16 *, 0x11A);
    return 1;
}
