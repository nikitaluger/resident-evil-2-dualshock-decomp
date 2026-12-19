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

M2C_UNK turnTowardPoint(void *, s16, s16, M2C_UNK);   /* extern */
M2C_UNK turnAngleToward(void *, s16, M2C_UNK);        /* extern */
s32 Rnd();                                /* extern */
M2C_UNK playerClimbCheck(void *);                      /* extern */

/**
 * Look-around AI action. While the look-around flag is set it counts a
 * 0x3D-frame timer, then picks a random turn angle and steers toward it for
 * 0xF frames. Once that finishes, or when no turn is active, it either
 * switches to routine 0x101 when the target is close, or turns toward the
 * target point and checks for a climbable edge.
 */
void enemyAiLookAround(EnemyAiWork *pWork) {
    s32 randValue;
    s32 turnOffset;
    u16 nextTimer;
    u16 nextTimer2;

    if (pWork->flags110 & 1) {
        if (!(pWork->flags21C & 0x1000)) {
            nextTimer = pWork->turnTimer + 1;
            pWork->turnTimer = nextTimer;
            if ((s16) nextTimer >= 0x3D) {
                pWork->flags21C |= 0x1000;
                randValue = Rnd();
                turnOffset = (((randValue >> (Rnd() & 3)) & 1) << 8) - 0x880;
                pWork->turnTimer = 0xF;
                pWork->turnAngle = pWork->cdirY - turnOffset;
                return;
            }
        }
        if (!(pWork->flags110 & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(pWork->flags21C & 0x1000)) {
        pWork->turnTimer = 0U;
block_7:
        if (pWork->flags21C & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16) pWork->turnTimer != 0) {
        turnAngleToward(pWork, pWork->turnAngle, 0x50);
        nextTimer2 = pWork->turnTimer - 1;
        pWork->turnTimer = nextTimer2;
        if ((nextTimer2 << 0x10) == 0) {
            pWork->flags21C &= 0xEFFF;
        }
    } else {
block_11:
        if (pWork->targetDist < 0xBB8U) {
            pWork->routine = 0x101;
            return;
        }
        turnTowardPoint(pWork, pWork->targetX, pWork->targetZ, 0x38);
        playerClimbCheck(pWork);
    }
}
