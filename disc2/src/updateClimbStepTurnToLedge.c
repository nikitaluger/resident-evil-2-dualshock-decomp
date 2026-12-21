struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 gClimbBaseVec;
extern u8 gClimbFlags;
s32 updateClimbStepTurn(u8 *pPlayer, s32 targetX, s32 targetZ);
void setBitFlag(s32 bitArray, u32 bitIndex);

/**
 * Initializes the climb target height, step-turns the player toward the ledge target, and advances
 * to the climb action once the turn completes.
 */
void updateClimbStepTurnToLedge(u8 *pPlayer) {
    struct SV3 baseVec;
    u8 state;

    baseVec = gClimbBaseVec;
    state = pPlayer[PL_CLIMB_STATE];
    if (state != 0) {
        if (state != 1) {
            return;
        }
        goto block_4;
    }
    *(s32 *)(pPlayer + PL_CLIMB_TARGET_Y) = baseVec.a + 0x70000;
    pPlayer[PL_CLIMB_STATE] = 1;
block_4:
    if (updateClimbStepTurn(pPlayer, *(s32 *)(pPlayer + PL_CLIMB_TARGET_X), *(s32 *)(pPlayer + PL_CLIMB_TARGET_Z)) & 0xFF) {
        setBitFlag((s32)&gClimbFlags, pPlayer[PL_CLIMB_BIT_IDX]);
        pPlayer[PL_ACTION] = 6;
        pPlayer[PL_CLIMB_STATE] = 0;
        if (*(u16 *)(pPlayer + PL_CLIMB_FLAG2) & 4) {
            pPlayer[PL_ACTION] = 21;
            pPlayer[PL_CLIMB_STATE] = 2;
        }
    }
}
