extern s32 gSeqTrackWork[];
extern s16 g_seqTrackCount;
extern s16 g_seqVoiceCount;

/* One sequencer voice, 0xB0 bytes; a track owns a run of these.  Only the
 * fields touched by initSeqTrackVoices are named, the rest are padding. */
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
 * Sets up the sequencer's track/voice work.  Stores the track and voice counts,
 * points each track at its slice of the base work area (baseWork + track *
 * voices * sizeof(SeqVoice)), then resets every voice of every track: status to
 * 0xFF, note and runtime state to 0, and the four 7-bit levels to 0x7F.
 */
void initSeqTrackVoices(s32 baseWork, s16 trackCount, s16 voiceCount) {
int __repair_literal;
char __repair_stack_padding[16];

    s32 track;
    s32 voice;

    g_seqTrackCount = trackCount;
    g_seqVoiceCount = voiceCount;
    track = 0;
__repair_literal = 0;

    if (trackCount > __repair_literal) {
        do {
            gSeqTrackWork[track] = baseWork + ((track * voiceCount) * 0xB0);
            track += 1;
        } while (track < trackCount);
    }
    track = 0;
    if (g_seqTrackCount > 0) {
        do {
            voice = 0;
            if (g_seqVoiceCount > 0) {
                do {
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
                    ((SeqVoice *)gSeqTrackWork[track])[voice].f5C = 0x7F;
                    ((SeqVoice *)gSeqTrackWork[track])[voice].f5E = 0x7F;
                    voice += 1;
                } while (voice < g_seqVoiceCount);
            }
            track += 1;
        } while (track < g_seqTrackCount);
    }
}
