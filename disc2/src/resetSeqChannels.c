typedef s32 M2C_UNK;
M2C_UNK ssSetSeqVol(s16, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK playVoiceById(s16);
extern s32 g_seqTrackMask;
extern s32 gSeqTrackWork[];
extern s16 g_seqVoiceCount;

/* One sequencer voice, 0xB0 bytes; a track owns a run of these.  Only the
 * fields this code touches are named, the rest are padding. */
typedef struct SeqVoice {
    u8 pad0[0x22];
    u8 status;      /* 0x22: voice status, reset to 0xFF */
    s8 note;        /* 0x23: current note, reset to 0 */
    u8 pad24[0x24];
    s16 f48;        /* 0x48: runtime state, reset to 0 */
    s16 f4A;
    s16 f4C;
    s16 f4E;
    u8 pad50[8];
    s16 f58;        /* 0x58: 7-bit level, reset to 0x7F */
    s16 f5A;
    s16 f5C;
    s16 f5E;
    u8 pad60[0x38];
    s32 f98;        /* 0x98: runtime state, reset to 0 */
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
} SeqVoice;

/**
 * Stops one sequencer track: silences its sequence, stops the voice, clears
 * the track's bit in g_seqTrackMask and resets the status, note, levels and
 * runtime state of every voice the track owns.
 */
void resetSeqChannels(s16 track) {
    s32 voice;

    ssSetSeqVol(track, 0, 0, 1);
    playVoiceById(track);
    g_seqTrackMask &= ~(1 << track);
    for (voice = 0; voice < g_seqVoiceCount; voice++) {
        ((SeqVoice *)gSeqTrackWork[track])[voice].f98 = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].status = 0xFF;
        ((SeqVoice *)gSeqTrackWork[track])[voice].note = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f48 = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f4A = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f9C = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].fA0 = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f4C = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].fAC = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].fA8 = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].fA4 = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f4E = 0;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f58 = 0x7F;
        ((SeqVoice *)gSeqTrackWork[track])[voice].f5A = 0x7F;
    }
}
