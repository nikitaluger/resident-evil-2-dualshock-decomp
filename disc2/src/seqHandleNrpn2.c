typedef struct SeqTrackWork {
    s32 timePos;      /* 0x00: current playback time */
    s32 unk04;        /* 0x04 */
    s32 loopStartPos; /* 0x08: time saved at the loop point */
    u8 unk0C[9];      /* 0x0C */
    s8 loopActive;    /* 0x15 */
    u8 unk16[5];      /* 0x16 */
    s8 lastParam;     /* 0x1B: last NRPN parameter handled */
    u8 loopPending;   /* 0x1C */
    u8 loopCnt;       /* 0x1D: remaining loop repeats */
    u8 unk1E;         /* 0x1E */
    u8 eventCnt;      /* 0x1F */
    u8 unk20[0x70];   /* 0x20 */
    s32 deltaTime;    /* 0x90: ticks until the next event */
} SeqTrackWork;

extern s32 *gSeqTrackWork[];
s32 seqReadDeltaTime(s32 seqId, s16 trackNo);

/**
 * NRPN data-entry handler (control change 8) for one sequence track.
 * Parameter 0x14 marks a loop point (saving the track time), 0x1E jumps back
 * to it while the loop counter lasts, and any other parameter is recorded and
 * counted.  Every path refreshes the track's delta time from the sequence.
 */
void seqHandleNrpn2(s16 seqId, s16 trackNo, u8 value) {
    SeqTrackWork *pTrack;
    u8 loopCnt;
    u32 loopCntU;

    pTrack = (SeqTrackWork *)((u8 *)gSeqTrackWork[seqId] + (trackNo * 0xB0));
    switch (value) {
        case 0x14:
            pTrack->lastParam = value;
            pTrack->loopPending = 1;
            pTrack->deltaTime = seqReadDeltaTime(seqId, trackNo);
            pTrack->loopStartPos = pTrack->timePos;
            return;
        case 0x1E:
            loopCnt = pTrack->loopCnt;
            loopCntU = loopCnt & 0xFF;
            pTrack->lastParam = value;
            if (loopCntU == 0) {
                pTrack->loopActive = 0;
                pTrack->deltaTime = seqReadDeltaTime(seqId, trackNo);
                return;
            }
            if (loopCntU < 0x7FU) {
                pTrack->loopCnt = loopCnt - 1;
                pTrack->deltaTime = seqReadDeltaTime(seqId, trackNo);
                if (pTrack->loopCnt != 0) {
                    pTrack->timePos = pTrack->loopStartPos;
                    return;
                }
                pTrack->loopActive = 0;
                return;
            }
            seqReadDeltaTime(seqId, trackNo);
            pTrack->deltaTime = 0;
            pTrack->timePos = pTrack->loopStartPos;
            return;
        default:
            pTrack->lastParam = value;
            pTrack->eventCnt = pTrack->eventCnt + 1;
            pTrack->deltaTime = seqReadDeltaTime(seqId, trackNo);
            return;
    }
}
