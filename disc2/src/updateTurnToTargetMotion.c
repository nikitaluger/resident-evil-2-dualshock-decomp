/* identical to func_800626BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void spawnActorParticleBurst(u8 *arg0);

/**
 * One step of an actor action state machine. State 0 starts the shared turn
 * motion (0x70009), arms the motion flags and spawns a particle burst when the
 * actor is below its reference height; state 1 keeps turning the actor toward
 * its tracked target while the animation advances; state 2 switches the actor
 * to move step 1 with move mode 7.
 */
void updateTurnToTargetMotion(u8 *pActor, s32 kan, s32 seq) {
    s32 state;
    s32 posY;
    u8 *pTarget;

    state = pActor[7];
    if (state == 1) {
        goto block_9;
    }
    if (state < 2) {
        if (state == 0) {
            goto init;
        }
        return;
    }
    if (state == 2) {
        goto case2;
    }
    return;

init:
    pActor[7] = 1;
    *(s32 *)(pActor + 0x14C) = 0x70009;
    pActor[0x16B] = 6;
    pActor[0x1C0] |= 0x12;
    posY = *(s16 *)(pActor + 0x10C);
    *(u16 *)(pActor + 0x21C) |= 0x4000;
    if ((posY != 0) && (posY < *(s16 *)(pActor + 0x1C2))) {
        spawnActorParticleBurst(pActor);
    }

block_9:
    pTarget = *(u8 **)(pActor + 0x1B4);
    if (pTarget != pActor) {
        turnTowardPoint(pActor, *(s32 *)(pTarget + 0x38), *(s32 *)(pTarget + 0x40), 0xD8);
    }
    pActor[7] += advanceAnimationFrame(pActor, kan, seq, 0x200);
    return;

case2:
    *(s16 *)(pActor + 6) = 1;
    pActor[0x14E] = 7;
    return;
}
