extern char gSeqTrackWork[];
void SeVmKeyOn(s16 voiceId, u8 program, u8 tone, s32 note, s32 velocity, s32 pan);
void svmKeyOffMatchingVoices(s16 voiceId, u8 program, u8 tone, s32 note);

/**
 * Triggers or releases a sequencer note for a track channel, using the track's current program,
 * tone, and pan unless the channel is muted or velocity is zero.
 */
void seqTriggerNoteEvent(s32 seqNo, s16 trackNo, s32 note, s32 velocityArg) {
    u8 *track;
    u16 velocity;
    u8 ch;
    u8 pan;
    u8 *chBase;

    track = (u8 *)(*(s32 *)((char *)gSeqTrackWork + ((seqNo << 0x10) >> 0xE)) + trackNo * 0xB0);
    velocity = (u8)velocityArg;
    ch = track[0x17];
    chBase = track + ch;
    pan = chBase[0x27];
    if (velocityArg & 0xFF) {
        if (((*(s16 *)(track + 0x80) >> ch) & 1) == 0) {
            SeVmKeyOn((s16)(seqNo | (trackNo << 8)), track[0x26], chBase[0x37], note & 0xFF, velocity, pan);
        }
    } else {
        svmKeyOffMatchingVoices((s16)(seqNo | (trackNo << 8)), track[0x26], chBase[0x37], note & 0xFF);
    }
}
