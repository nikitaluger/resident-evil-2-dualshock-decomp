extern s32 gSystemFlg[];
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void requestEnemySoundEffect(s32 arg0, u8 *arg1);
void footSetPlayer(u8 *pEm, u32 Mode, u32 Foot_no);

/**
 * Per-frame enemy action state handler. State 0 arms motion sequence 0x70002, clears the
 * action work fields, flags the enemy and plays sound effect 3; state 1 advances the motion
 * sequence and accumulates its result into the state byte; state 2 hands control back to the
 * AI (routine 7). Foot placement runs every frame unless the enemy is off the ground.
 */
void updateEnemyAction(u8 *pActor, u32 kanData, u32 motionData) {
    s32 actionState;

    actionState = pActor[6];
    if (actionState == 1) {
        goto block_7;
    }
    if (actionState < 2) {
        if (actionState == 0) {
            goto init;
        }
        goto end;
    }
    if (actionState == 2) {
        goto case2;
    }
    goto end;

init:
    *(s32 *)(pActor + 0x14C) = 0x70002;
    pActor[6] = 1;
    *(s32 *)(pActor + 0x144) = 0;
    *(s16 *)(pActor + 0x148) = 0;
    pActor[0x1C0] = 1;
    pActor[0x1D3] |= 0x80;
    requestEnemySoundEffect(3, pActor);
    *(gSystemFlg + 0) |= 0x04000000;

block_7:
    pActor[6] += updateMotionSequence(pActor, kanData, motionData, 0x200);
    goto end;

case2:
    *(s32 *)(pActor + 4) = 7;

end:
    if (pActor[0x14E] == 0) {
        footSetPlayer(pActor, 0, 1);
    }
}
