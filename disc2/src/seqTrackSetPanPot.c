/* identical to func_8007AD8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSeqTrackWork[];
void svmSetVoiceVolPan(s16 arg0, u8 arg1, u8 arg2, u16 arg3, u32 arg4);
s32 seqReadDeltaTime(s16 arg0, s16 arg1);

/**
 * Handles the MIDI CC pan-pot event for a sequence track channel by applying the new pan to its
 * active voice, storing the pan value, and advancing to the next delta time.
 */
void seqTrackSetPanPot(s16 trackNo, s16 channel, s8 pan) {
    u8 *track;
    u8 *channelWork;
    u8 channelIdx;

    track = (u8 *)((u32)gSeqTrackWork[trackNo] + channel * 0xB0);
    channelIdx = track[0x17];
    channelWork = track + channelIdx;
    svmSetVoiceVolPan((s16)(trackNo | (channel << 8)), track[0x26], channelWork[0x37], *(u16 *)(track + channelIdx * 2 + 0x60), (u8) pan);
    channelWork[0x27] = pan;
    *(s32 *)(track + 0x90) = seqReadDeltaTime(trackNo, channel);
}
