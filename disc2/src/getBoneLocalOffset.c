/* identical to getBoneLocalOffset in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gCurrentActor;

/**
 * Looks up the current animation sequence entry for the active enemy and writes the selected bone's
 * local offset into the output vector.
 */
void getBoneLocalOffset(u8 *outOffset, u32 reverse, u8 *skeleton, u8 *sequence) {
    u8 *enemy;
    u32 *seqEntry;
    u32 no;
    u32 frameCount;
    u32 recordSize;
    u8 *boneData;

    enemy = gCurrentActor;
    seqEntry = (u32 *)sequence + enemy[0x14C];
    frameCount = *seqEntry & 0xFFFF;
    if (reverse != 0) {
        seqEntry = (u32 *)(sequence + (*seqEntry >> 0x10)) + (s32)(frameCount - enemy[0x14D] - 1);
    } else {
        seqEntry = (u32 *)(sequence + (*seqEntry >> 0x10)) + enemy[0x14D];
    }
    boneData = skeleton + *(u16 *)(skeleton + 2);
    recordSize = *(u16 *)(skeleton + 6);
    while ((*seqEntry & 0x8000) != 0) {
        seqEntry++;
    }
    boneData += (recordSize >> 2) * (*seqEntry & 0xFFF) * 4;
    *(u16 *)(outOffset + 0) = *(u16 *)(boneData + 6);
    *(s16 *)(outOffset + 2) = (s16)*(s32 *)(boneData + 8);
    *(u16 *)(outOffset + 4) = *(u16 *)(boneData + 10);
}
