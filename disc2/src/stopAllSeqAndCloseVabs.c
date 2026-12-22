/* identical to func_80059514 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void resetSeqChannel(s16);
void stopSeqPlayback(s16);
s32 isSeqTrackPlaying(s8, s32);
s32 resetAllSpuVoices(s32);
void releaseVabSlot(s8);
extern s8 gReverbFlag;
extern u8 gVabId[];
extern u8 gSeqCounter[];
extern s8 gSeqTrack0Id;
extern s32 gMovieDrawXOffset;
extern s32 gMainVabBodySize;
extern s32 gRoomVabSize;

/* Stops every playing music sequence, closes all loaded VAB sound banks, resets SPU voices, and clears track/VAB state for the next scene or room load. */ void stopAllSeqAndCloseVabs(void) {
    s32 trackIdx;
    s8 *trackIdPtr;
    s8 *vabIdPtr;
    s8 trackId;
    s8 vabId;
    s32 negOne;

    trackIdPtr = &gSeqTrack0Id;
    trackIdx = 0;
    gRoomVabSize = 0;
    gMainVabBodySize = 0;
    gReverbFlag = 0;
    do {
        if (gSeqCounter[trackIdx] != 0) {
            if ((isSeqTrackPlaying(*trackIdPtr, 0) << 0x10) != 0) {
                stopSeqPlayback((s16) *trackIdPtr);
            }
            gSeqCounter[trackIdx] = 0;
        }
        trackId = *trackIdPtr;
        if (trackId >= 0) {
            resetSeqChannel((s16) trackId);
            (&gSeqTrack0Id)[trackIdx] = -1;
        }
        trackIdPtr += 8;
        trackIdx += 8;
    } while ((u32) trackIdPtr < (u32) &gMovieDrawXOffset);
    resetAllSpuVoices(0);
    negOne = -1;
    vabIdPtr = gVabId;
    do {
        vabId = *vabIdPtr;
        if (vabId != negOne) {
            releaseVabSlot(vabId);
            *vabIdPtr = negOne;
        }
        vabIdPtr += 1;
    } while ((u32) vabIdPtr < (u32) (gVabId + 7));
}
