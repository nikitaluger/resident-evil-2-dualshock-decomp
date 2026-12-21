s32 seqReadDeltaTime(s16 arg0, s16 arg1);
void svmApplyPitchBendToVoices(s16 arg0, u8 arg1, u8 arg2, u8 arg3);
extern u8 *gSeqTrackWork[];

/**
 * Handles a sequencer pitch-bend event by reading the bend value from the track
 * stream, applying it to active voices, then scheduling the next delta time.
 */
void seqHandlePitchBend(s16 seqIdx, s16 trackIdx) {
    u8 *track;
    u8 *cmdPtr;

    track = gSeqTrackWork[seqIdx] + trackIdx * 0xB0;
    cmdPtr = *(u8 **)track;
    *(u8 **)track = cmdPtr + 1;
    svmApplyPitchBendToVoices((s16)(seqIdx | (trackIdx << 8)), *(u8 *)(track + 0x26), *(u8 *)((u32) * (u8 *)(track + 0x17) + (u32)track + 0x37), *cmdPtr);
    *(s32 *)(track + 0x90) = seqReadDeltaTime(seqIdx, trackIdx);
}
