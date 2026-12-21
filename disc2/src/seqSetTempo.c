s32 seqReadDeltaTime(s32 seq_no, s16 track_no);

/* Live timing state of one SEQ track (full record is 0xB0 bytes; only the
 * fields this handler touches are named). */
typedef struct SeqTrack {
    u8 *seq_ptr;      /* 0x00: event stream cursor */
    u8 pad04[0x4C];
    s16 resolution;   /* 0x50: ticks per beat */
    s16 unk52;        /* 0x52: tick step, -1 when the fraction below is used */
    s16 unk54;        /* 0x54: tick step or fractional remainder */
    u8 pad56[0x3A];
    s32 delta_value;  /* 0x90: ticks to the next event */
    s32 tempo_scale;  /* 0x94: 60000000 / tempo */
} SeqTrack;

extern SeqTrack *gSeqTrackWork[32];
extern s32 gSeqTickRate;

/**
 * Tempo meta-event handler for one SEQ track: reads the 24-bit tempo value
 * from the event stream, recomputes the track's tick scaling against the
 * vblank rate (the same math initSeqTrack does at load time) and then advances
 * the track's delta time.  Installed as SSFCALL.metaevent by SsSeqOpen.
 */
void seqSetTempo(s16 seq_no, s16 track_no) {
    SeqTrack *track;
    u8 *p;
    s32 tempo;
    u32 tick_base;
    u32 value;
    u32 limit;
    u32 fraction;
    u8 tempoHi;
    u8 tempoMid;
    u8 tempoLo;

    track = (SeqTrack *)((u32)gSeqTrackWork[seq_no] + track_no * 0xB0);
    p = track->seq_ptr;
    track->seq_ptr = p + 1;
    tempoHi = *p;
    track->seq_ptr = p + 2;
    tempoMid = p[1];
    track->seq_ptr = p + 3;
    tempoLo = p[2];
    tempo = 0x03938700 / (s32)((tempoHi << 0x10) | (tempoMid << 0x8) | tempoLo);
    tick_base = track->resolution * tempo;
    value = tick_base * 0xA;
    limit = ((gSeqTickRate << 4) - gSeqTickRate) << 2;
    track->tempo_scale = tempo;
    if (value < limit) {
        value = (u32)(gSeqTickRate * 0x258) / tick_base;
        track->unk52 = (s16)value;
        track->unk54 = (s16)value;
    } else {
        track->unk52 = -1;
        fraction = (u32)(track->resolution * track->tempo_scale * 0xA) / limit;
        track->unk54 = (s16)fraction;
        if ((u32)(gSeqTickRate * 0x1E) < (u32)((track->resolution * track->tempo_scale * 0xA) % limit)) {
            track->unk54 = (s16)(fraction + 1);
        }
    }
    track->delta_value = seqReadDeltaTime((s32)seq_no, track_no);
}
