/* identical to func_8005A888 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void seqTrackStartPlay(s16); /* matched callee */
extern s32 gSysFlag;
extern s8 gSeqCounter;
extern u8 gSeqReq0;
extern s8 gSeqTrack0Id;
extern s8 gSeqTrack1Active;
extern u8 gSeqReq1;
extern s8 gSeqTrack1Id;
extern s8 gSeqTrack2Active;
extern u8 gSeqReq2;
extern s8 gSeqTrack2Id;

/**
 * Starts the sequence tracks pending in the three SEQCTR channels (the same 8-byte records bgmControl
 * indexes as gSeqCounter[3]): for each channel whose request byte is 0 and whose track id is valid, it
 * calls seqTrackStartPlay to start the track and sets the channel's busy flag. Skipped entirely while
 * gSysFlag has bit 0x2000 set (demo mode).
 */
void startPendingSeqTracks(void) {
    if (!(gSysFlag & 0x2000)) {
        if ((gSeqReq0 != 0xFF) && (gSeqReq0 == 0) && (gSeqTrack0Id >= 0)) {
            seqTrackStartPlay((s16) gSeqTrack0Id);
            gSeqCounter = 1;
        }
        if ((gSeqReq1 != 0xFF) && (gSeqReq1 == 0) && (gSeqTrack1Id >= 0)) {
            seqTrackStartPlay((s16) gSeqTrack1Id);
            gSeqTrack1Active = 1;
        }
        if ((gSeqReq2 != 0xFF) && (gSeqReq2 == 0) && (gSeqTrack2Id >= 0)) {
            seqTrackStartPlay((s16) gSeqTrack2Id);
            gSeqTrack2Active = 1;
        }
    }
}
