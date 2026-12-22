/* identical to func_80061714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void turnTowardPoint(u8 *, s32, s32, s16);
s32 getTurnDirection(u8 *, s32, s32, s16);
void stepTurnTowardAngle(u8 *, s16, s16);
s32 randByte(void);
void tryPlayerLedgeClimbOrDrop(u8 *);
s32 isFacingAwayFrom(void *, void *);
extern u8 *gNearestEnemy;
extern u16 gNearestEnemyDist;
extern u8 gEnemyAiIndex[];
extern void (*gEnemyAiHandlers[])(u8 *, u16);
extern u8 gPlayerWork[];

typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x6E];
    u16 m76;
    char pad78[0x96];
    u16 m10E;
    s32 m110;
    char pad114[0x3D];
    s8 m151;
    char pad152[0x72];
    s16 m1C4;
    s16 m1C6;
    char pad1C8[0x28];
    u32 m1F0;
    char pad1F4[0x28];
    u16 m21C;
    u16 m21E;
    s16 m220;
    char pad222[0x2];
    u16 m224;
} A;

typedef struct {
    char pad0[0x8];
    u8 f8;
    char pad9[0x2F];
    s32 m38;
    char pad3C[0x4];
    s32 m40;
} B;

/**
 * Per-frame player action update. Drives the turn-toward-angle timer, dispatches the nearest enemy's
 * AI handler on contact, and switches the player's action state based on distance thresholds, then
 * applies movement toward the target and handles ledge climb/drop.
 */
void updatePlayerAction(u8 *arg0) {
    s32 targetX;
    s32 targetY;
    s32 step;
    s32 randVal;
    s32 angleOfs;
    u16 turnTimer;
    u16 turnTimer2;
    B *enemy;
    u32 dist;

    enemy = (B *)gNearestEnemy;
    dist = gNearestEnemyDist;
    if (((A *)arg0)->m110 & 1) {
        if (!(((A *)arg0)->m21C & 0x1000)) {
            turnTimer = ((A *)arg0)->m224 + 1;
            ((A *)arg0)->m224 = turnTimer;
            if ((s16)turnTimer >= 0x3D) {
                ((A *)arg0)->m21C |= 0x1000;
                randVal = randByte();
                angleOfs = (((randVal >> (randByte() & 3)) & 1) << 8) - 0x880;
                ((A *)arg0)->m224 = 0x1E;
                ((A *)arg0)->m220 = (s16)(((A *)arg0)->m76 - angleOfs);
                return;
            }
        }
        if (!(((A *)arg0)->m110 & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(((A *)arg0)->m21C & 0x1000)) {
        ((A *)arg0)->m224 = 0U;
block_7:
        if (((A *)arg0)->m21C & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16)((A *)arg0)->m224 != 0) {
        stepTurnTowardAngle(arg0, ((A *)arg0)->m220, 0x28);
        turnTimer2 = ((A *)arg0)->m224 - 1;
        ((A *)arg0)->m224 = turnTimer2;
        if ((turnTimer2 << 0x10) == 0) {
            ((A *)arg0)->m21C &= 0xEFFF;
        }
    } else {
block_11:
        if (enemy != NULL) {
            if (((A *)arg0)->m151 != 0) {
                gEnemyAiHandlers[gEnemyAiIndex[enemy->f8]](arg0, ((A *)arg0)->m10E);
            }
            if ((dist < 0x7D0U) && (dist < ((A *)arg0)->m1F0)) {
                gEnemyAiHandlers[gEnemyAiIndex[enemy->f8]](arg0, ((A *)arg0)->m10E);
            }
        }
        if ((u16)((A *)arg0)->m21E < 0x12CU) {
            ((A *)arg0)->m4 = 0xB01;
            return;
        }
        if ((u16)((A *)arg0)->m21E >= 0x1389U) {
            ((A *)arg0)->m4 = 0x201;
            return;
        }
        if ((u16)((A *)arg0)->m21E < 0x7D0U) {
            if (gPlayerWork[5] == 2) {
                if (isFacingAwayFrom(arg0, gPlayerWork) == 0) {
                    ((A *)arg0)->m4 = 0x301;
                    return;
                }
            }
        }
        if ((dist < 0x5DCU) && (getTurnDirection(arg0, enemy->m38, enemy->m40, 0x4B0) == 0) && (step = -0x28, (((A *)arg0)->m110 & 1) == 0)) {
            targetX = enemy->m38;
            targetY = enemy->m40;
        
        turnTowardPoint(arg0, targetX, targetY, step);} else {
            targetX = (s32)((A *)arg0)->m1C4;
            targetY = (s32)((A *)arg0)->m1C6;
            step = 0x28;
        
        turnTowardPoint(arg0, targetX, targetY, step);}
        tryPlayerLedgeClimbOrDrop(arg0);
    }
}
