extern char gSeqChannelTable[];
void seqNoteOn(s16 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5);
void svmKeyOffMatchingVoices(s16 arg0, u8 arg1, u8 arg2, s32 arg3);

/**
 * Handles a sequencer note-on event for a sequence/track slot. Looks up the channel state and, when
 * velocity is non-zero and the channel mute bit is clear, starts the note; when velocity is zero, keys
 * off matching voices instead.
 */
void seqHandleNoteOn(s32 seq, s16 sep, s32 note, s32 velocity) {
    u8 *seqChannel;
    u16 noteVelocity;
    u8 midiChannel;
    u8 pan;
    u8 *channelData;

    seqChannel = (u8 *)(*(s32 *)((char *)gSeqChannelTable + ((seq << 0x10) >> 0xE)) + sep * 0xB0);
    noteVelocity = (u8)velocity;
    midiChannel = seqChannel[0x17];
    channelData = seqChannel + midiChannel;
    pan = channelData[0x27];
    if (velocity & 0xFF) {
        if (((*(s16 *)(seqChannel + 0x80) >> midiChannel) & 1) == 0) {
            seqNoteOn((s16)(seq | (sep << 8)), seqChannel[0x26], channelData[0x37], note & 0xFF, noteVelocity, pan);
        }
    } else {
        svmKeyOffMatchingVoices((s16)(seq | (sep << 8)), seqChannel[0x26], channelData[0x37], note & 0xFF);
    }
}
