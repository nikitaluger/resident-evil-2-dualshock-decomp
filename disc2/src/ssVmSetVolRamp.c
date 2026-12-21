/* identical to func_8007A188 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gSeqTrackWork[];

/**
 * Starts a volume ramp on a sequence track: unless the track is flagged muted or locked, it stores the
 * target volume and ramp length and computes the per-step volume increment, whose sign follows the
 * direction of the ramp.
 */
void ssVmSetVolRamp(s32 seqIndex, s16 trackIndex, s16 arg2, s32 rampLength) {
    s32 trackFlags;
    s32 absVolume;
    u8 *track;

    track = *(u8 **)((char *)&gSeqTrackWork + ((seqIndex << 0x10) >> 0xE)) + trackIndex * 0xB0;
    trackFlags = *(s32 *)(track + 0x98);
    if (!(trackFlags & 4)) {
        if (!(trackFlags & 0x100)) {
            if (arg2 != 0) {
        absVolume = (arg2 >= 0) ? arg2 : -arg2;
        *(s16 *)(track + 0x48) = arg2;
        *(s32 *)(track + 0x9C) = rampLength;
        *(s16 *)(track + 0x4A) = arg2;
        *(s32 *)(track + 0xA0) = rampLength;
        if (rampLength >= absVolume) {
            *(s16 *)(track + 0x4C) = rampLength / absVolume;
            return;
        }
        *(s16 *)(track + 0x4C) = -(absVolume / rampLength);
            }
        }
    }
}
