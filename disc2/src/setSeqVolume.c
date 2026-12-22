/* identical to func_8007F018 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gSeqTrackWork[];
void ssSetSeqVol(s32 arg0, u16 arg1, u16 arg2, s32 arg3);

/**
 * Sets a sequence track's left/right volume, applying it immediately or
 * storing it pending based on the track state.
 */
void setSeqVolume(s16 trackIndex, s16 volLeft, s16 volRight) {
    u8 *track;

    track = gSeqTrackWork[trackIndex];
    if (*(s32 *)(track + 0x98) != 1) {
        *(s16 *)(track + 0x58) = volLeft;
        *(s16 *)(track + 0x5A) = volRight;
    } else {
        ssSetSeqVol(trackIndex, volLeft, volRight, 1);
    }
}
