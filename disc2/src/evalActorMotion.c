/* identical to evalActorMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Evaluates one actor motion keyframe: selects the sequence frame (forward or reverse), reads the
 * keyframe's speed values from the Kan data, and updates the actor's motion delta (0x144-0x148) and
 * previous speed (0x20C-0x210), re-reading the first keyframe when the sequence starts.
 */
void evalActorMotion(u8 *pActor, u8 *pKan, u8 *pSeq, u32 reverse) {
    u32 *pSeqBase;
    u32 *pSeqFrame;
    u32 nFrame;
    s16 spdX;
    s16 spdY;
    s16 spdZ;
    u32 kanIndex;
    u32 *pKey;

    pSeqBase = (u32 *)pSeq;
    pSeqFrame = pSeqBase + pActor[0x14C];
    nFrame = *pSeqFrame & 0xFFFF;
    if (reverse != 0) {
        pSeqFrame = (u32 *)((u32)pSeqBase + (*pSeqFrame >> 0x10)) + (s32)(nFrame - pActor[0x14D] - 1);
    } else {
        pSeqFrame = (u32 *)((u32)pSeqBase + (*pSeqFrame >> 0x10)) + pActor[0x14D];
    }
    pKey = (u32 *)(pKan + ((u16 *)pKan)[1]);
    kanIndex = ((u32 *)pKan)[1] >> 0x12;
    pKey += kanIndex * (*pSeqFrame & 0xFFF);
    spdX = ((s16 *)pKey)[3];
    spdY = pKey[2];
    spdZ = pKey[2] >> 0x10;
    if (pActor[0x14D] == 0) {
        *(s32 *)(pActor + 0x20C) = 0;
        *(s16 *)(pActor + 0x210) = 0;
        if (reverse != 0) {
            *(s16 *)(pActor + 0x20C) = spdX;
            *(s16 *)(pActor + 0x20E) = spdY;
            *(s16 *)(pActor + 0x210) = spdZ;
            pSeqFrame = pSeqBase + pActor[0x14C];
            pSeqFrame = (u32 *)((u32)pSeqBase + (*pSeqFrame >> 0x10));
            pKey = (u32 *)(pKan + ((u16 *)pKan)[1]);
            pKey += kanIndex * (*pSeqFrame & 0xFFF);
            *(s16 *)(pActor + 0x20C) += pKey[1] >> 0x10;
            *(s16 *)(pActor + 0x20E) += pKey[2];
            *(s16 *)(pActor + 0x210) += pKey[2] >> 0x10;
        }
    }
    *(s16 *)(pActor + 0x144) = spdX - *(s16 *)(pActor + 0x20C);
    *(s16 *)(pActor + 0x146) = spdY - *(s16 *)(pActor + 0x20E);
    *(s16 *)(pActor + 0x148) = spdZ - *(s16 *)(pActor + 0x210);
    *(s32 *)(pActor + 0x20C) = spdX | (spdY << 0x10);
    *(s16 *)(pActor + 0x210) = spdZ;
}
