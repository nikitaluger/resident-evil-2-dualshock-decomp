/* Common actor work fields used by the target-selection routines.  Player and
 * enemies share this layout. */
typedef struct EnemyActor {
    u32 actorFlags;         /* 0x000: bit 0x04000000 = can be targeted */
    s32 action;             /* 0x004: action id consumed by the AI dispatcher */
    u8 pad0[0x10E - 8];
    u16 statusFlags;        /* 0x10E: low nibble = state, 0x2000 = dead, bit 0 = dying */
    u8 pad1[0x154 - 0x110];
    u16 targetFlags;        /* 0x154: 0x4000/0x2000/0x8000 describe the acquired target */
    s16 life;               /* 0x156: hit points; negative = dead */
    u8 pad2[0x1B4 - 0x158];
    struct EnemyActor *targetActor; /* 0x1B4: current target */
    u8 pad3[0x22A - 0x1B8];
    u8 targetCooldown;      /* 0x22A: frames before target selection runs again */
} EnemyActor;

extern EnemyActor *gNearestEnemy;
EnemyActor *enemyAiPickNearestTarget(EnemyActor *, EnemyActor *);
EnemyActor *enemyAiPickAlternateTarget(EnemyActor *, EnemyActor *);

/**
 * Chooses an attack target for an enemy.  When targetCooldown has expired it
 * starts from the nearest actor, and while the enemy is in state 0xA it
 * re-picks the nearest in-front one, swapping to an alternate when that one is
 * dead or unavailable.  A live target is stored in targetActor together with
 * action 0x501 and the target flags that record how it was acquired.
 */
void enemyAiChooseTarget(EnemyActor *self, s32 statusFlags) {
    EnemyActor *target;

    target = gNearestEnemy;
    if (self->targetCooldown == 0) {
        if ((statusFlags & 0xF) == 0xA) {
            target = enemyAiPickNearestTarget(self, target);
            if (target == NULL) {
                return;
            }
            if (target->life < 0 || (target->statusFlags & 0x2000)) {
                target = enemyAiPickAlternateTarget(self, target);
            }
        }
        if (target != NULL && target->life >= 0) {
            if (!(target->statusFlags & 0x2000)) {
                self->action = 0x501;
                self->targetActor = target;
                self->targetFlags = (self->targetFlags & 0x1FFF) | 0x4000;
            } else if ((target->statusFlags & 1) && (target->actorFlags & 0x04000000)) {
                self->action = 0x501;
                self->targetActor = target;
                self->targetFlags = (self->targetFlags & 0x1FFF) | 0x2000;
            }
        }
    }
}
