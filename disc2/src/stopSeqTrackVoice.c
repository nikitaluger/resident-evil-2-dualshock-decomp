/* identical to func_8007E060 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSeqTrackWork[];
void playVoiceById(s16 arg0, s32 arg1);

/**
 * Stops a sequenced voice on a track: keys off the voice by its combined track/voice ID,
 * clears the voice's active byte, and clears the pending-stop flag in the track voice state.
 */
void stopSeqTrackVoice(s32 trackNo, s32 voiceNo) {
    s32 *pTrackSlot;
    s32 voiceIdShifted;
    s32 voiceOfs;
    void *voiceEntry2;
    void *voiceEntry;
    s32 trackShift;
    s32 *trackWork;
    s16 voiceNo16;

    trackShift = trackNo << 0x10;
    trackWork = gSeqTrackWork;
    pTrackSlot = (s32 *)((trackShift >> 0xE) + (s32)trackWork);
    voiceNo16 = voiceNo;
    voiceOfs = voiceNo16 * 0xB0;
    voiceIdShifted = voiceNo << 8;
    voiceEntry = (void *)((u32)*pTrackSlot + voiceOfs);
    playVoiceById((s16)(trackNo | voiceIdShifted), voiceIdShifted);
    *(u8 *)((u8 *)voiceEntry + 0x14) = 0;
    voiceEntry2 = (void *)(voiceOfs + (u32)*pTrackSlot);
    *(s32 *)((u8 *)voiceEntry2 + 0x98) &= ~2;
}
