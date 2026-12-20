/**
 * Computes the X/Y/Z motion speed for the current sequence frame from the Kan motion data and stores
 * the delta from the previous speed at pEm+0x144, then records the new speed in the accumulator at
 * pEm+0x20C. On frame 0 the accumulator is reset (and, for reversed playback, seeded with the current
 * speed plus the previous frame's motion).
 */
void updateMotionVelocity(u8 *pWork, u8 *pKan, u8 *pSeqData, u32 reverseFlag) {
    u32 *pSeqBase;
    u32 *pSeq;
    u32 frameNum;
    s16 spdX;
    s16 spdY;
    s16 spdZ;
    u32 kanIdx;
    u32 *pMotion;

    pSeqBase = (u32 *)pSeqData;
    pSeq = pSeqBase + pWork[0x14C];
    frameNum = *pSeq & 0xFFFF;
    if (reverseFlag != 0) {
        pSeq = (u32 *)((u32)pSeqBase + (*pSeq >> 0x10)) + (s32)(frameNum - pWork[0x14D] - 1);
    } else {
        pSeq = (u32 *)((u32)pSeqBase + (*pSeq >> 0x10)) + pWork[0x14D];
    }
    pMotion = (u32 *)(pKan + ((u16 *)pKan)[1]);
    kanIdx = ((u32 *)pKan)[1] >> 0x12;
    pMotion += kanIdx * (*pSeq & 0xFFF);
    spdX = ((s16 *)pMotion)[3];
    spdY = pMotion[2];
    spdZ = pMotion[2] >> 0x10;
    if (pWork[0x14D] == 0) {
        *(s32 *)(pWork + 0x20C) = 0;
        *(s16 *)(pWork + 0x210) = 0;
        if (reverseFlag != 0) {
            *(s16 *)(pWork + 0x20C) = spdX;
            *(s16 *)(pWork + 0x20E) = spdY;
            *(s16 *)(pWork + 0x210) = spdZ;
            pSeq = pSeqBase + pWork[0x14C];
            pSeq = (u32 *)((u32)pSeqBase + (*pSeq >> 0x10));
            pMotion = (u32 *)(pKan + ((u16 *)pKan)[1]);
            pMotion += kanIdx * (*pSeq & 0xFFF);
            *(s16 *)(pWork + 0x20C) += pMotion[1] >> 0x10;
            *(s16 *)(pWork + 0x20E) += pMotion[2];
            *(s16 *)(pWork + 0x210) += pMotion[2] >> 0x10;
        }
    }
    *(s16 *)(pWork + 0x144) = spdX - *(s16 *)(pWork + 0x20C);
    *(s16 *)(pWork + 0x146) = spdY - *(s16 *)(pWork + 0x20E);
    *(s16 *)(pWork + 0x148) = spdZ - *(s16 *)(pWork + 0x210);
    *(s32 *)(pWork + 0x20C) = spdX | (spdY << 0x10);
    *(s16 *)(pWork + 0x210) = spdZ;
}
