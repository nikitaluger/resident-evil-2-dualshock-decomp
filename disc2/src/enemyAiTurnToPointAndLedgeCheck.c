/* identical to func_80061F68 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
M2C_UNK stepTurnTowardAngle(void *, s16, M2C_UNK);        /* extern */
s32 randByte();                                /* extern */
M2C_UNK tryPlayerLedgeClimbOrDrop(void *);                      /* extern */

/**
 * enemyAiTurnToPointAndLedgeCheck: Makes an active enemy face its target point step by step,
 * then, once the turn is done, checks distance to the player; if close enough it
 * advances the enemy's routine, otherwise it turns toward the target point and
 * tests for a climbable/droppable ledge. Returns void.
 */
void enemyAiTurnToPointAndLedgeCheck(void *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;

    if (((EnemyTurnWork *) arg0)->activeFlag & 1) {
        if (!(((EnemyTurnWork *) arg0)->flags & 0x1000)) {
            temp_v0 = ((EnemyTurnWork *) arg0)->turnTimer + 1;
            ((EnemyTurnWork *) arg0)->turnTimer = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                ((EnemyTurnWork *) arg0)->flags = (u16) (((EnemyTurnWork *) arg0)->flags | 0x1000);
                temp_s0 = randByte();
                temp_s0_2 = (((temp_s0 >> (randByte() & 3)) & 1) << 8) - 0x880;
                ((EnemyTurnWork *) arg0)->turnTimer = 0xFU;
                ((EnemyTurnWork *) arg0)->targetAngle = (s16) (((EnemyTurnWork *) arg0)->dir - temp_s0_2);
                return;
            }
        }
        if (!(((EnemyTurnWork *) arg0)->activeFlag & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(((EnemyTurnWork *) arg0)->flags & 0x1000)) {
        ((EnemyTurnWork *) arg0)->turnTimer = 0U;
block_7:
        if (((EnemyTurnWork *) arg0)->flags & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16) ((EnemyTurnWork *) arg0)->turnTimer != 0) {
        stepTurnTowardAngle(arg0, ((EnemyTurnWork *) arg0)->targetAngle, 0x50);
        temp_v0_2 = ((EnemyTurnWork *) arg0)->turnTimer - 1;
        ((EnemyTurnWork *) arg0)->turnTimer = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            ((EnemyTurnWork *) arg0)->flags = (u16) (((EnemyTurnWork *) arg0)->flags & 0xEFFF);
        }
    } else {
block_11:
        if ((u16) ((EnemyTurnWork *) arg0)->distToPlayer < 0xBB8U) {
            ((EnemyTurnWork *) arg0)->routine = 0x101;
            return;
        }
        turnTowardPoint(arg0, ((EnemyTurnWork *) arg0)->targetX, ((EnemyTurnWork *) arg0)->targetZ, 0x38);
        tryPlayerLedgeClimbOrDrop(arg0);
    }
}
