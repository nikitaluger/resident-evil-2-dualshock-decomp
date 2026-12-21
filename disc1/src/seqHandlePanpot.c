extern s32 *gSeqChannelTable[];
void svmSetVoiceVolPan(s16 arg0, u8 arg1, u8 arg2, u16 arg3, u32 arg4);
s32 readSeqDeltaTime(s16 arg0, s16 arg1);

/**
 * Handles a sequencer panpot event: updates the MIDI channel pan, applies volume and pan to the voice,
 * and stores the next delta time.
 */
void seqHandlePanpot(s16 arg0, s16 arg1, s8 arg2) {
    u8 *ch;
    u8 *chData;
    u8 midiChannel;

    ch = (u8 *)((u32)gSeqChannelTable[arg0] + arg1 * 0xB0);
    midiChannel = ch[0x17];
    chData = ch + midiChannel;
    svmSetVoiceVolPan((s16)(arg0 | (arg1 << 8)), ch[0x26], chData[0x37], *(u16 *)(ch + midiChannel * 2 + 0x60), (u8) arg2);
    chData[0x27] = arg2;
    *(s32 *)(ch + 0x90) = readSeqDeltaTime(arg0, arg1);
}
