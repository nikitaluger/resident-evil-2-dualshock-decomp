extern u8 *gPlayerEm;

/**
 * Resolves one bone of the player's current animation frame and copies its
 * position out. The frame is picked from the sequence table, scanning forward
 * to the first non-terminator entry, and the bone record is indexed by the
 * frame's bone number. Writes x, y and z at pOut.
 */
void getBonePosition(u8 *pOut, u32 reverseFlag, u8 *pKan, u8 *pSeq) {
    u8 *pPlayer;
    u32 *pFrame;
    u32 no;
    u32 frameNum;
    u32 boneRecHi;
    u8 *pBone;

    pPlayer = gPlayerEm;
    pFrame = (u32 *)pSeq + pPlayer[0x14C];
    frameNum = *pFrame & 0xFFFF;
    if (reverseFlag != 0) {
        pFrame = (u32 *)(pSeq + (*pFrame >> 0x10)) + (s32)(frameNum - pPlayer[0x14D] - 1);
    } else {
        pFrame = (u32 *)(pSeq + (*pFrame >> 0x10)) + pPlayer[0x14D];
    }
    pBone = pKan + *(u16 *)(pKan + 2);
    boneRecHi = *(u16 *)(pKan + 6);
    while ((*pFrame & 0x8000) != 0) {
        pFrame++;
    }
    pBone += (boneRecHi >> 2) * (*pFrame & 0xFFF) * 4;
    *(u16 *)(pOut + 0) = *(u16 *)(pBone + 6);
    *(s16 *)(pOut + 2) = (s16)*(s32 *)(pBone + 8);
    *(u16 *)(pOut + 4) = *(u16 *)(pBone + 10);
}
