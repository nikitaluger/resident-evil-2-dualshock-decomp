/* identical to func_8007E230 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 seqStartTrack();
s32 playVoiceById();
extern char gSeqTrackWork[];

/**
 * Sequencer repeat handler for one score track: increments the repeat counter, rewinds the track while
 * repeats remain, and when they run out clears the loop flags, starts the next track (if any),
 * retriggers its voice and resets the delta time.
 */
void seqRepeatTrack(s16 seqNo, s16 sepNo) {
    s32 *ppTrack;
    s32 trackOffset;
    s32 nextReadPtr;
    s32 repeatCur;
    s32 repeatMax;
    void *pTrack;
    void *pFlags1;
    void *pFlags2;
    void *pFlags3;
    void *pFlags4;
    void *pFlags5;

    repeatCur = (s32) (seqNo << 0x10);
    repeatMax = (s32 *) gSeqTrackWork;
    ppTrack = (s32 *) ((s8 *) repeatMax + (repeatCur >> 0xE));
    trackOffset = sepNo * 0xB0;
    pTrack = *ppTrack + trackOffset;
    repeatCur = M2C_FIELD(pTrack, u8 *, 0x21);
    repeatMax = M2C_FIELD(pTrack, u8 *, 0x20);
    repeatCur = repeatCur + 1;
    M2C_FIELD(pTrack, u8 *, 0x21) = repeatCur;
    if (repeatMax == 0) {
        M2C_FIELD(pTrack, s32 *, 0x88) = 0;
        M2C_FIELD(pTrack, s8 *, 0x1C) = 0;
        M2C_FIELD(pTrack, s32 *, 0x90) = 0;
        if (M2C_FIELD((trackOffset + *ppTrack), s32 *, 0x98) & 0x400) {
            M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 0xC);
            return;
        }
        M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 4);
        return;
    }
    if ((u32) (repeatCur & 0xFF) < (u32) repeatMax) {
        M2C_FIELD(pTrack, s32 *, 0x88) = 0;
        M2C_FIELD(pTrack, s8 *, 0x1C) = 0;
        M2C_FIELD(pTrack, s32 *, 0x90) = 0;
        if (M2C_FIELD((trackOffset + *ppTrack), s32 *, 0x98) & 0x400) {
            M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 0xC);
            nextReadPtr = M2C_FIELD(pTrack, s32 *, 0xC);
        } else {
            M2C_FIELD(pTrack, s32 *, 0) = (s32) M2C_FIELD(pTrack, s32 *, 4);
            nextReadPtr = M2C_FIELD(pTrack, s32 *, 4);
        }
        M2C_FIELD(pTrack, s32 *, 8) = nextReadPtr;
        return;
    }
    pFlags1 = trackOffset + *ppTrack;
    M2C_FIELD(pFlags1, s32 *, 0x98) &= ~1;
    pFlags2 = trackOffset + *ppTrack;
    M2C_FIELD(pFlags2, s32 *, 0x98) &= ~8;
    pFlags3 = trackOffset + *ppTrack;
    M2C_FIELD(pFlags3, s32 *, 0x98) &= ~2;
    pFlags4 = trackOffset + *ppTrack;
    M2C_FIELD(pFlags4, s32 *, 0x98) |= 0x200;
    pFlags5 = trackOffset + *ppTrack;
    M2C_FIELD(pFlags5, s32 *, 0x98) |= 4;
    M2C_FIELD(pTrack, s8 *, 0x14) = 0;
    if (M2C_FIELD((trackOffset + *ppTrack), s32 *, 0x98) & 0x400) {
        M2C_FIELD(pTrack, s32 *, 8) = (s32) M2C_FIELD(pTrack, s32 *, 0xC);
    } else {
        M2C_FIELD(pTrack, s32 *, 8) = (s32) M2C_FIELD(pTrack, s32 *, 4);
    }
    if (M2C_FIELD(pTrack, u8 *, 0x22) != 0xFF) {
        M2C_FIELD(pTrack, s8 *, 0x14) = 0;
        seqStartTrack(M2C_FIELD(pTrack, u8 *, 0x22), M2C_FIELD(pTrack, u8 *, 0x23), trackOffset, ppTrack);
        playVoiceById((s16) (seqNo | (sepNo << 8)));
    }
    playVoiceById((s16) (seqNo | (sepNo << 8)));
    M2C_FIELD(pTrack, s32 *, 0x90) = (s32) M2C_FIELD(pTrack, s16 *, 0x54);
}
