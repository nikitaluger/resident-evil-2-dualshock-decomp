/* identical to func_8007ACBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gSeqTrackWork[];
s32 seqReadDeltaTime(s16 arg0, s16 arg1);
void svmSetVoiceVolPan(s16 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4);

/**
 * MIDI CC main-volume handler: applies the volume to the track channel's active voices, stores it in the channel volume slot, and advances to the next delta time.
 */
void seqTrackSetMainVol(s16 trackNo, s16 channel, u8 volume) {
    u8 *track;
    s32 channelIdx;
    u8 *channelWork;

    track = gSeqTrackWork[trackNo] + channel * 0xB0;
    channelIdx = *(u8 *)(track + 0x17);
    channelWork = track + channelIdx;
    svmSetVoiceVolPan((s16)(trackNo | (channel << 8)), *(u8 *)(track + 0x26), *(u8 *)(channelWork + 0x37), volume, *(u8 *)(channelWork + 0x27));
    *(s16 *)(track + channelIdx * 2 + 0x60) = volume;
    *(s32 *)(track + 0x90) = seqReadDeltaTime(trackNo, channel);
}
