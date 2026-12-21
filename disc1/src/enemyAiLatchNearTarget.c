typedef struct {
    u8 pad0[4];
    s32 action;
    u8 pad1[0x154 - 8];
    u16 statusFlg;
    u8 pad2[0x1B4 - 0x156];
    void *pTarget;
    u8 pad3[0x22A - 0x1B8];
    u8 f22A;
} SA;

typedef struct {
    u32 beFlg;
    u8 pad1[0x10E - 4];
    u16 type;
    u8 pad2[0x156 - 0x110];
    s16 life;
} SB;

extern SB *gNearEnemies;
extern u16 gNearEnemyDist;

/**
 * Latches the nearest nearby enemy as this actor's target. When the actor's f22A is 0
 * and that enemy is alive, a close non-player enemy (distance < 2500) is taken with
 * action 0x501 and status flag 0x4000, while an attackable player enemy takes flag
 * 0x2000 instead. Sibling of enemyAiAcquireTarget.
 */
void enemyAiLatchNearTarget(SA *actor) {
    SB *target;
    u16 dist;

    target = gNearEnemies;
    dist = gNearEnemyDist;
    if ((actor->f22A == 0) && (target != NULL) && (target->life >= 0)) {
        if (!(target->type & 0x2000) && (dist < 0x9C4U)) {
            actor->action = 0x501;
            actor->pTarget = target;
            actor->statusFlg = (actor->statusFlg & 0x1FFF) | 0x4000;
        } else if ((target->life >= 0) && (target->type & 1) && (target->beFlg & 0x04000000)) {
            actor->action = 0x501;
            actor->pTarget = target;
            actor->statusFlg = (actor->statusFlg & 0x1FFF) | 0x2000;
        }
    }
}
