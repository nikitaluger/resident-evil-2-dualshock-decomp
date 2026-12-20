s32 SsIsEos(s16 seq, s16 ch);
void SsSeqPauseWrapper(s16 seq);
void SsSeqReplayWrapper(s16 seq);
void SsSeqSetVol(s16 seq, s16 volL, s16 volR);
extern u8 gBgmChannel[];
extern u8 gBgmChannelVolume[];
extern u8 gVolumeBgm;

/**
 * Pauses or resumes the three BGM sequencer channels. On resume (resume != 0)
 * each paused slot (state 5) gets its stored volume scaled by the BGM volume
 * setting, is replayed and is marked playing (1). On pause (resume == 0) each
 * playing slot (state 1) that has reached the end of its sequence is silenced,
 * paused and marked 5.
 */
void sndBgmPause(s32 resume) {
    s16 volume;
    s32 volOffset;
    s32 playingState;
    s32 pausedState;
    char *pState;
    char *pChannel;
    char *pChannels;

    pausedState = 5;
    playingState = 1;
    pChannels = (char *)gBgmChannel;
    pState = pChannels + 0x18;
    pChannel = pChannels + 0x1A;
    volOffset = 0x18;
    do {
        pState -= 8;
        pChannel -= 8;
        volOffset -= 8;
        if (resume != 0) {
            if (*(u8 *)pState == pausedState) {
                volume = (s16)((*(u16 *)(gBgmChannelVolume + volOffset) * gVolumeBgm) / 100);
                SsSeqSetVol((s16) *(s8 *)pChannel, volume, volume);
                SsSeqReplayWrapper((s16) *(s8 *)pChannel);
                *(u8 *)pState = (u8)playingState;
            }
        } else if ((*(u8 *)pState == playingState) && ((SsIsEos((s16) *(s8 *)pChannel, 0) << 0x10) != 0)) {
            SsSeqSetVol((s16) *(s8 *)pChannel, 0, 0);
            SsSeqPauseWrapper((s16) *(s8 *)pChannel);
            *(u8 *)pState = (u8)pausedState;
        }
    } while (pState != (char *)gBgmChannel);
}
