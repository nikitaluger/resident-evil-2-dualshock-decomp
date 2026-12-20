void func_8007E0FC(s16, s16);
void SsSndCrescendo(s32, s32);
void SsSndDecrescendo(s32, s32);
void func_8007E060(s32, s32);
void func_8007E914(s32, s32);
void resetSeqChannel(s32, s32);
void updateSeqChannelVolume(s32, s32);
void updateSpuVoices(void);
extern s32 gSndEvFlag;
extern u32 gSsSeqOpenFlag;
extern s32 gSeqChannels;
extern s16 gSeqCount;
extern s16 gSeqChannelCount;

/**
 * Updates active sequencer channels each tick, dispatching per-channel flag handlers and clearing
 * consumed channel events.
 */
void updateSeqChannelStates(void) {
    s32 seqIdx;
    s32 *seqBase;
    s32 *chanBase;
    s32 voiceIdx;
    s32 chanOffset;
    s32 voiceShift;
    s32 chanIdx;
    s32 seqShift;
    s32 seqId;
    s32 pad[4];

    if (gSndEvFlag != 1) {
        gSndEvFlag = 1;
        seqIdx = 0;
        updateSpuVoices();
        if (gSeqCount > 0) {
            seqBase = &gSeqChannels;
            do {
                if (gSsSeqOpenFlag & (1 << seqIdx)) {
                    chanIdx = 0;
                    if (gSeqChannelCount > 0) {
                        chanBase = seqBase;
                        seqShift = seqIdx << 16;
                        seqId = seqShift >> 16;
                        voiceShift = 0;
                        chanOffset = 0;
                        do {
                            if (*(s32 *) (chanOffset + *chanBase + 0x98) & 1) {
                                voiceIdx = voiceShift >> 16;
                                func_8007E0FC(seqId, (s16) voiceIdx);
                                if (*(s32 *) (chanOffset + *chanBase + 0x98) & 0x10) {
                                    SsSndCrescendo(seqId, voiceIdx);
                                }
                                if (*(s32 *) (chanOffset + *chanBase + 0x98) & 0x20) {
                                    SsSndDecrescendo(seqId, voiceIdx);
                                }
                                if (*(s32 *) (chanOffset + *chanBase + 0x98) & 0x40) {
                                    updateSeqChannelVolume(seqId, voiceIdx);
                                }
                                if (*(s32 *) (chanOffset + *chanBase + 0x98) & 0x80) {
                                    updateSeqChannelVolume(seqId, voiceIdx);
                                }
                            }
                            if (*(s32 *) (chanOffset + *chanBase + 0x98) & 2) {
                                func_8007E060(seqShift >> 16, voiceShift >> 16);
                            }
                            if (*(s32 *) (chanOffset + *chanBase + 0x98) & 8) {
                                func_8007E914(seqShift >> 16, voiceShift >> 16);
                            }
                            if (*(s32 *) (chanOffset + *chanBase + 0x98) & 4) {
                                resetSeqChannel(seqShift >> 16, voiceShift >> 16);
                                *(s32 *) (chanOffset + *chanBase + 0x98) = 0;
                            }
                            voiceShift += 0x10000;
                            chanOffset += 176;
                            chanIdx += 1;
                        } while (chanIdx < gSeqChannelCount);
                    }
                }
                seqBase += 1;
                seqIdx += 1;
            } while (seqIdx < gSeqCount);
        }
        gSndEvFlag = 0;
    }
}
