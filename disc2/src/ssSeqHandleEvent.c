/* Per-track sound-sequence work record (0xB0 bytes). */
typedef struct SeqTrack {
    u8 *pCur;        /* 0x00: next event byte in the track stream */
    u8 pad04[0x22];
    u8 unk26;        /* 0x26 */
    u8 pad27[0x69];
    s32 deltaTime;   /* 0x90: ticks until the next event */
    u8 pad94[0x1C];
} SeqTrack;

extern SeqTrack *gSeqTrackWork[];
s32 seqReadDeltaTime(s32 track, s16 idx);
extern void (*D_800CBC08)(s16, s16, u8);
extern void (*D_800CBC0C)(s16, s16, u8);
extern void (*D_800CBC10)(s16, s16, u8);
extern void (*D_800CBC14)(s16, s16, u8);
extern void (*D_800CBC18)(s16, s16, u8);
extern void (*D_800CBC1C)(s16, s16, u8);
extern void (*D_800CBC20)(s16, s16, u8);
extern void (*D_800CBC24)(s16, s16, u8);
extern void (*D_800CBC28)(s16, s16, u8);
extern void (*D_800CBC2C)(s16, s16, u8);
extern void (*D_800CBC30)(s16, s16, s32);

/**
 * Decodes one sound-sequence event: takes the next byte from a track's stream
 * and dispatches on its opcode.  Most opcodes call a per-event handler pointer,
 * opcode 0 stores the byte in the track record, and any opcode without a
 * handler just refreshes the track's delta time.
 */
void ssSeqHandleEvent(s16 track, s16 idx, s32 opcodeArg) {
    SeqTrack *trackWork;
    u8 *pCur;
    u8 event;
    s32 opcode;
    s16 trackNo;
    s16 subNo;

    trackNo = track;
    subNo = idx;
    trackWork = gSeqTrackWork[trackNo] + subNo;
    pCur = trackWork->pCur;
    opcode = opcodeArg & 0xFF;
    trackWork->pCur = pCur + 1;
    event = *pCur;

    switch (opcode) {
    case 0x0:
        trackWork->unk26 = event;
        trackWork->deltaTime = seqReadDeltaTime(trackNo, subNo);
        return;
    case 0x6:
        D_800CBC08(trackNo, subNo, event);
        return;
    case 0x7:
        D_800CBC0C(trackNo, subNo, event);
        return;
    case 0xA:
        D_800CBC10(trackNo, subNo, event);
        return;
    case 0xB:
        D_800CBC14(trackNo, subNo, event);
        return;
    case 0x40:
        D_800CBC18(trackNo, subNo, event);
        return;
    case 0x5B:
        D_800CBC2C(trackNo, subNo, event);
        return;
    case 0x62:
        D_800CBC1C(trackNo, subNo, event);
        return;
    case 0x63:
        D_800CBC20(trackNo, subNo, event);
        return;
    case 0x64:
        D_800CBC24(trackNo, subNo, event);
        return;
    case 0x65:
        D_800CBC28(trackNo, subNo, event);
        return;
    case 0x79:
        ((void (*)(s16, s16))D_800CBC30)(trackNo, subNo);
        return;
    default:
        trackWork->deltaTime = seqReadDeltaTime((s16)track, (s16)idx);
        return;
    }
}
