typedef struct {
    u8 pad00[4];
    /* 0x04 */ s32 Routine_0;
    u8 pad08[0x30];
    /* 0x38 */ s32 Pos_x;
    /* 0x3C */ s32 Pos_y;
    /* 0x40 */ s32 Pos_z;
    u8 pad44[0xCA];
    /* 0x10E */ u16 Type;
    u8 pad110[0x44];
    /* 0x154 */ u16 Status_flg;
    /* 0x156 */ s16 Life;
    u8 pad158[0x5C];
    /* 0x1B4 */ void *pTarget;
} EnemyWork;

extern EnemyWork *gNearEnemies;
extern u16 gNearEnemyDist;

/**
 * Latches the nearby enemy as this actor's target when it is alive, close
 * (distance < 2500) and within a vertical window. Sets action 0x501 and the
 * target-attitude status bits: 0x4000 on acquisition, 0x8000 when the target
 * is far below the actor, and 0x2000 when it is at a reachable height.
 */
void enemyAiLatchNearTargetByHeight(EnemyWork *actor) {
    s32 dy;
    u16 status;
    u32 range;
    u16 dist;

    dist = gNearEnemyDist;
    if (gNearEnemies != NULL) {
        dy = gNearEnemies->Pos_y - actor->Pos_y;
        if ((gNearEnemies->Life >= 0) && ((gNearEnemies->Type & 0x2000) == 0) && (dist < 0x9C4)) {
            range = (dy + 0x1387) & 0xFFFF;
            if (range < 0x1B57U) {
                actor->Routine_0 = 0x501;
                actor->pTarget = gNearEnemies;
                status = (actor->Status_flg & 0x1FFF) | 0x4000;
                actor->Status_flg = status;
                if (range < 0xBB7U) {
                    actor->Status_flg = (status & 0x1FFF) | 0x8000;
                }
                if ((u32)((dy + 0x1F3) & 0xFFFF) < 0x9C3U) {
                    actor->Status_flg = (actor->Status_flg & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
