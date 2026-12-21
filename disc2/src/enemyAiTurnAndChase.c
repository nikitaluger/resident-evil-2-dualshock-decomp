void turnTowardPoint(u8 *, s32, s32, s16);
s32 getTurnDirection(u8 *, s32, s32, s16);
void stepTurnTowardAngle(u8 *, s16, s16);
s32 randByte(void);
void tryPlayerLedgeClimbOrDrop(u8 *);
extern u8 *gNearestEnemy;
extern u16 gNearestEnemyDist;

typedef struct {
    char pad0[0x4];
    s32 actionState;      /* 0x004: action id consumed by the AI dispatcher */
    char pad8[0x6E];
    u16 facingAngle;      /* 0x076: actor facing, 12-bit angle */
    char pad78[0x98];
    s32 flags;            /* 0x110: bit 0 = turn/glance behaviour enabled */
    char pad114[0xB0];
    s16 targetX;          /* 0x1C4: point to turn toward */
    s16 targetZ;          /* 0x1C6 */
    char pad1C8[0x54];
    u16 turnFlags;        /* 0x21C: bit 0x1000 = turning to a glance angle */
    u16 aimDist;          /* 0x21E: distance to the aim point */
    s16 glanceAngle;      /* 0x220: angle to turn toward while glancing */
    char pad222[0x2];
    u16 turnTimer;        /* 0x224: frames left in the glance turn */
} ActorWork;

typedef struct {
    char pad0[0x38];
    s32 posX;             /* 0x38: world position X */
    char pad3C[0x4];
    s32 posZ;             /* 0x40: world position Z */
} EnemyPos;

/**
 * Per-frame enemy AI for a humanoid actor (a variant of enemyAiTurnAndDecide).
 * It runs the same glance-turn timer, but when the turn is not active it picks
 * action 0x101 if the aim distance is under 0xBB8.  Otherwise it turns toward the
 * nearest enemy (0x400 cone test, negative step when this actor is not in its
 * turn mode) or toward its stored target point, then runs the shared ledge
 * climb/drop check.
 */
void enemyAiTurnAndChase(u8 *arg0) {
    s32 targetX;
    s32 targetZ;
    s32 turnStep;
    s32 rnd;
    s32 angleOffset;
    u16 timer;
    u16 timer2;
    EnemyPos *nearestEnemy;
    u16 nearestDist;

    nearestEnemy = (EnemyPos *)gNearestEnemy;
    nearestDist = gNearestEnemyDist;
    if (((ActorWork *)arg0)->flags & 1) {
        if (!(((ActorWork *)arg0)->turnFlags & 0x1000)) {
            timer = ((ActorWork *)arg0)->turnTimer + 1;
            ((ActorWork *)arg0)->turnTimer = timer;
            if ((s16)timer >= 0x3D) {
                ((ActorWork *)arg0)->turnFlags |= 0x1000;
                rnd = randByte();
                angleOffset = (((rnd >> (randByte() & 3)) & 1) << 8) - 0x880;
                ((ActorWork *)arg0)->turnTimer = 0xF;
                ((ActorWork *)arg0)->glanceAngle = (s16)(((ActorWork *)arg0)->facingAngle - angleOffset);
                return;
            }
        }
        if (!(((ActorWork *)arg0)->flags & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(((ActorWork *)arg0)->turnFlags & 0x1000)) {
        ((ActorWork *)arg0)->turnTimer = 0U;
block_7:
        if (((ActorWork *)arg0)->turnFlags & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16)((ActorWork *)arg0)->turnTimer != 0) {
        stepTurnTowardAngle(arg0, ((ActorWork *)arg0)->glanceAngle, 0x50);
        timer2 = ((ActorWork *)arg0)->turnTimer - 1;
        ((ActorWork *)arg0)->turnTimer = timer2;
        if ((timer2 << 0x10) == 0) {
            ((ActorWork *)arg0)->turnFlags &= 0xEFFF;
        }
    } else {
block_11:
        if ((u16)((ActorWork *)arg0)->aimDist < 0xBB8U) {
            ((ActorWork *)arg0)->actionState = 0x101;
            return;
        }
        if ((nearestDist < 0x7D0U) && (getTurnDirection(arg0, nearestEnemy->posX, nearestEnemy->posZ, 0x400) == 0) && (turnStep = -0x38, (((ActorWork *)arg0)->flags & 1) == 0)) {
            targetX = nearestEnemy->posX;
            targetZ = nearestEnemy->posZ;

        turnTowardPoint(arg0, targetX, targetZ, turnStep);} else {
            targetX = (s32)((ActorWork *)arg0)->targetX;
            targetZ = (s32)((ActorWork *)arg0)->targetZ;
            turnStep = 0x38;

        turnTowardPoint(arg0, targetX, targetZ, turnStep);}
        tryPlayerLedgeClimbOrDrop(arg0);
    }
}
