typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad1[0x154 - 8];
    u16 f154;
    u8 pad2[0x1B4 - 0x156];
    void *f1B4;
    u8 pad3[0x22A - 0x1B8];
    u8 f22A;
} SA;

typedef struct {
    u32 f0;
    u8 pad1[0x10E - 4];
    u16 f10E;
    u8 pad2[0x156 - 0x110];
    s16 f156;
} SB;

extern SB *gNearEnemies;
void *enemyPickNearestTarget(SA *, SB *);
void *enemyPickOtherTarget(SA *, SB *);

/**
 * Acquires a target for an enemy actor on move 0xA. It first asks enemyPickNearestTarget for the
 * closest nearby enemy; if that one is dead or flagged 0x2000 it asks enemyPickOtherTarget instead. A
 * live target is latched into the actor's target field with action id 0x501, setting flag 0x4000
 * normally or 0x2000 when the target is the player and the actor is allowed to attack.
 */
void enemyAiAcquireTarget(SA *actor, s32 moveId) {
    SB *target;

    target = gNearEnemies;
    if (actor->f22A == 0) {
        if ((moveId & 0xF) == 0xA) {
            target = enemyPickNearestTarget(actor, target);
            if (target == NULL) {
                return;
            }
            if (target->f156 < 0 || (target->f10E & 0x2000)) {
                target = enemyPickOtherTarget(actor, target);
            }
        }
        if (target != NULL && target->f156 >= 0) {
            if (!(target->f10E & 0x2000)) {
                actor->f4 = 0x501;
                actor->f1B4 = target;
                actor->f154 = (actor->f154 & 0x1FFF) | 0x4000;
            } else if ((target->f10E & 1) && (target->f0 & 0x04000000)) {
                actor->f4 = 0x501;
                actor->f1B4 = target;
                actor->f154 = (actor->f154 & 0x1FFF) | 0x2000;
            }
        }
    }
}
