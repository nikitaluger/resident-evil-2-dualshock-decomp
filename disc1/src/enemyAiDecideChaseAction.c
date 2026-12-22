extern u8 enemyRoutineIndex[];
extern void (*gEnemyChaseActionHandlers[])(u8 *, s32);
extern u8 D_800CFBFD[];
extern s32 Player_Pos_x;
extern s32 Player_Pos_z;
extern u8 gEnemy1HitFlag;
extern u8 *gNearEnemies;

s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
s32 isTargetInFrontCone(void *arg0, void *arg1);

/**
 * Decides an enemy's next chase/attack state from distance, target angles, and nearby player/enemy conditions.
 */
void enemyAiDecideChaseAction(u8 *enemy) {
    s32 canReachTarget;
    s32 distScaled;
    s32 nextState;
    u16 targetDist;
    u8 *nearEnemy;

    if (enemy[6] == 0) {
        *(s8 *)(enemy + 0x151) = 0;
        distScaled = (*(s16 *)(enemy + 0x156) << 0xC) / *(s16 *)(enemy + 0x162);
        if (gEnemy1HitFlag & 1) {
            *(s8 *)(enemy + 0x151) = 1;
        }
        if (distScaled < 0x7D0) {
            *(s8 *)(enemy + 0x151) = 1;
        }
        if (distScaled < 0x320) {
            *(s8 *)(enemy + 0x151) = 2;
        }
    }
    nearEnemy = gNearEnemies;
    if ((nearEnemy != NULL) && (Room_player_flg[0] & 1)) {
        gEnemyChaseActionHandlers[enemyRoutineIndex[nearEnemy[8]]](enemy, *(u16 *)(enemy + 0x10E));
    }
    canReachTarget = getTurnDirection(enemy, *(s16 *)(enemy + 0x218), *(s16 *)(enemy + 0x21A), 0x400);
    if (*(u16 *)(enemy + 0x21C) & 0x8000) {
        nextState = 0xC01;
        if (canReachTarget == 0) {
            nextState = 0x101;
        }
        *(s32 *)(enemy + 4) = nextState;
    } else if (((*(u16 *)(enemy + 0x10E) & 0xF) == 0xA) && (*(u16 *)(enemy + 0x21E) >= 0x1F5U)) {
        nextState = 0xC01;
        if (canReachTarget == 0) {
            nextState = 0x101;
        }
        *(s32 *)(enemy + 4) = nextState;
    } else {
        targetDist = *(u16 *)(enemy + 0x21E);
        if (targetDist >= 0xBB9U) {
            nextState = 0xC01;
            if (canReachTarget == 0) {
                nextState = 0x101;
            }
            *(s32 *)(enemy + 4) = nextState;
        } else if (targetDist >= 0x1771U) {
            nextState = 0xD01;
            if (canReachTarget == 0) {
                nextState = 0x201;
            }
            *(s32 *)(enemy + 4) = nextState;
        } else if (((u32) *(u32 *)(enemy + 0x1F0) < 0xFA0U) && (D_800CFBFD[0] == 2) && (isTargetInFrontCone(enemy, &D_800CFBFD[-5]) == 0) && (getTurnDirection(enemy, Player_Pos_x, Player_Pos_z, 0x200) == 0)) {
            nextState = 0x301;
            *(s32 *)(enemy + 4) = nextState;
        } else if (((u32) *(u32 *)(enemy + 0x1F0) < 0x3E8U) && (D_800CFBFD[0] == 1) && (isTargetInFrontCone(enemy, &D_800CFBFD[-5]) == 0) && (getTurnDirection(enemy, Player_Pos_x, Player_Pos_z, 0x200) == 0)) {
            nextState = 0x301;
            *(s32 *)(enemy + 4) = nextState;
        }
    }
}
