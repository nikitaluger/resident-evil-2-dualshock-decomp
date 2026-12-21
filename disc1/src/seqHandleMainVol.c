extern u8 *gSeqChannelTable[];
s32 readSeqDeltaTime(s16 arg0, s16 arg1);
void svmSetVoiceVolPan(s16 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4);

/**
 * Handles a sequencer main-volume event: updates the MIDI channel's volume,
 * applies it to the voice with current pan, and stores the next delta time.
 */
void seqHandleMainVol(s16 seqAccessNum, s16 channelIdx, u8 volume) {
    u8 *ch;
    s32 midiChannel;
    u8 *chData;

    ch = gSeqChannelTable[seqAccessNum] + channelIdx * 0xB0;
    midiChannel = *(u8 *)(ch + 0x17);
    chData = ch + midiChannel;
    svmSetVoiceVolPan((s16)(seqAccessNum | (channelIdx << 8)), *(u8 *)(ch + 0x26), *(u8 *)(chData + 0x37), volume, *(u8 *)(chData + 0x27));
    *(s16 *)(ch + midiChannel * 2 + 0x60) = volume;
    *(s32 *)(ch + 0x90) = readSeqDeltaTime(seqAccessNum, channelIdx);
}
