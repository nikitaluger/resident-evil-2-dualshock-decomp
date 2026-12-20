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
 * Applies a collision push of (pushX, pushZ) to the actor's X/Z position.
 * `mode` bit 0/1 records, per axis, whether the push opposes the actor's
 * current motion (push sign XOR position-delta sign). A single opposing axis
 * is applied directly while its magnitude is below 0x191; otherwise the
 * smaller push is applied, allowing up to 0x321 in the two-axis case, and a
 * rejected push restores the previous position. Always returns 1.
 */
u32 scaApplyRectAxisPush(ScaCollisionWork *pEm, s16 *pOld, s32 pushX, s32 pushZ) {
    volatile s32 Rsv[2];
    s32 curX;
    s32 curZ;
    u32 mode;

    (void)pOld;
    (void)Rsv;
    mode = (u32)(pushX ^ (pEm->unk_84 - pEm->unk_118)) >> 31;
    mode |= ((u32)(pushZ ^ (pEm->unk_8C - pEm->unk_11A)) >> 30) & 2;
    curX = pEm->unk_84;
    curZ = pEm->unk_8C;

    switch (mode) {
    case 1:
        if (abs(pushX) < 0x191) {
            pEm->unk_84 = curX + pushX;
            return 1;
        }
        break;
    case 2:
        if (abs(pushZ) < 0x191) {
            pEm->unk_8C = curZ + pushZ;
            return 1;
        }
        break;
    case 3:
        break;
    default:
        goto agree;
    }

    if (abs(pushX) < abs(pushZ)) {
        if (abs(pushX) >= 0x321) {
            goto revert;
        }
        pEm->unk_84 += pushX;
    } else {
        if (abs(pushZ) >= 0x321) {
            goto revert;
        }
        pEm->unk_8C += pushZ;
    }
    return 1;

agree:
    if (abs(pushX) < abs(pushZ)) {
        pEm->unk_84 += pushX;
    } else {
        pEm->unk_8C += pushZ;
    }
    return 1;

revert:
    pEm->unk_84 = pEm->unk_118;
    pEm->unk_8C = pEm->unk_11A;
    return 1;
}
