/* identical to func_8007D720 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void advanceSeqChannel(s16, s16);
void ssSeqVolumeFadeIn(s32, s32);
void ssUpdateSeqVolume(s32, s32);
void stopSeqTrackVoice(s32, s32);
void activateSeqChannel(s32, s32);
void startSeqTrack(s32, s32);
void updateSeqTrackVolume(s32, s32);
void svmUpdateVoices(void);
extern s32 gSeqUpdating;
extern u32 g_seqTrackMask;
extern s32 gSeqTrackWork;
extern s16 g_seqTrackCount;
extern s16 g_seqVoiceCount;

/**
 * Per-frame sequencer update: for every active track it walks the track's voices and handles their
 * pending event bits (note on/off, volume fade, pitch/pan updates) by calling the matching
 * sound-driver handler, then clears the handled bits. A re-entrancy guard keeps it from running twice.
 */
void updateSeqTracks(void) {
    s32 trackIdx;
    s32 *pTrackCursor;
    s32 *pTrack;
    s32 voiceNo;
    s32 voiceOfs;
    s32 voiceFp;
    s32 voiceIdx;
    s32 trackFp;
    s32 trackNo;
    s32 pad[4];

    if (gSeqUpdating != 1) {
        gSeqUpdating = 1;
        trackIdx = 0;
        svmUpdateVoices();
        if (g_seqTrackCount > 0) {
            pTrackCursor = &gSeqTrackWork;
            do {
                if (g_seqTrackMask & (1 << trackIdx)) {
                    voiceIdx = 0;
                    if (g_seqVoiceCount > 0) {
                        pTrack = pTrackCursor;
                        trackFp = trackIdx << 16;
                        trackNo = trackFp >> 16;
                        voiceFp = 0;
                        voiceOfs = 0;
                        do {
                            if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 1) {
                                voiceNo = voiceFp >> 16;
                                advanceSeqChannel(trackNo, (s16) voiceNo);
                                if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 0x10) {
                                    ssSeqVolumeFadeIn(trackNo, voiceNo);
                                }
                                if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 0x20) {
                                    ssUpdateSeqVolume(trackNo, voiceNo);
                                }
                                if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 0x40) {
                                    updateSeqTrackVolume(trackNo, voiceNo);
                                }
                                if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 0x80) {
                                    updateSeqTrackVolume(trackNo, voiceNo);
                                }
                            }
                            if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 2) {
                                stopSeqTrackVoice(trackFp >> 16, voiceFp >> 16);
                            }
                            if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 8) {
                                activateSeqChannel(trackFp >> 16, voiceFp >> 16);
                            }
                            if (*(s32 *) (voiceOfs + *pTrack + 0x98) & 4) {
                                startSeqTrack(trackFp >> 16, voiceFp >> 16);
                                *(s32 *) (voiceOfs + *pTrack + 0x98) = 0;
                            }
                            voiceFp += 0x10000;
                            voiceOfs += 176;
                            voiceIdx += 1;
                        } while (voiceIdx < g_seqVoiceCount);
                    }
                }
                pTrackCursor += 1;
                trackIdx += 1;
            } while (trackIdx < g_seqTrackCount);
        }
        gSeqUpdating = 0;
    }
}
