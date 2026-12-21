/* identical to func_8007CC64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSeqTrackWork[];

/**
 * Prepares a sequencer track for playback by updating its control flags, unless the track is already
 * in a blocked or active state.
 */
void prepareSeqTrackPlay(s32 seqIndex, s16 trackIndex) {
    s32 *trackEntryPtr;
    s32 flags;
    s32 trackOffset;
    void *track;
    void *track2;
    void *track3;
    s32 seqOffset;
    s32 *base;

    seqOffset = seqIndex << 0x10;
    base = gSeqTrackWork;
    trackEntryPtr = (s32 *)((seqOffset >> 0xE) + (s32)base);
    trackOffset = trackIndex * 0xB0;
    track = (void *)((u32)*trackEntryPtr + trackOffset);
    flags = *(s32 *)((u8 *)track + 0x98);
    if (flags & 0x204) {
        goto end;
    }
    if (flags & 0x100) {
        goto end;
    }
    *(s32 *)((u8 *)track + 0x98) = flags & ~2;
    track2 = (void *)(trackOffset + (u32)*trackEntryPtr);
    *(s32 *)((u8 *)track2 + 0x98) |= 8;
    track3 = (void *)(trackOffset + (u32)*trackEntryPtr);
    *(s32 *)((u8 *)track3 + 0x98) |= 1;
end:
    ;
}
