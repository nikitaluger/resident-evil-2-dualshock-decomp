/* identical to func_80051A48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *volatile gCurrentActor;

/**
 * Offsets the current enemy's world position by the X/Y/Z deltas from an SCE AOT data record and marks
 * the enemy with flag 0x20000. Returns 0 as the AOT callback result.
 */
u32 aotOffsetEnemyPosition(void *pAot) {
    u8 *pEnemy;
    s16 *pOffset;

    pOffset = (s16 *)pAot;
    pEnemy = gCurrentActor;
    *(s32 *)(pEnemy + 0x38) += pOffset[0];
    *(s32 *)(pEnemy + 0x3C) += pOffset[1];
    *(s32 *)(pEnemy + 0x40) += pOffset[2];
    *(s32 *)(gCurrentActor + 0) |= 0x20000;
    return 0;
}
