/* identical to func_8007CD54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 ssSetSeqVol();
extern char gSeqTrackWork[];

/* Sets up a music-sequence track entry: copies the base timer into the fade fields, clears flags, sets the mode byte, and starts/stops the sequence volume via ssSetSeqVol. */ void setupSeqTrackPlayback(s32 track, s16 slot, s32 mode, s8 val) {
    s32 trackOff;
    char *trackWork;
    s32 *trackPtr;
    s32 modeByte;
    s32 slotOff;
    void *entry0;
    void *entry1;
    void *entry2;
    void *entry3;
    void *entry4;

    trackOff = track << 0x10;
    trackWork = gSeqTrackWork;
    trackPtr = (s32 *)((trackOff >> 0xE) + trackWork);
    slotOff = slot * 0xB0;
    entry0 = (void *)(*trackPtr + slotOff);
    *(s32 *)entry0 = *(s32 *)((s8 *)entry0 + 4);
    *(s32 *)((s8 *)entry0 + 8) = *(s32 *)((s8 *)entry0 + 4);
    *(s32 *)((s8 *)entry0 + 0xC) = *(s32 *)((s8 *)entry0 + 4);
    entry1 = (void *)(slotOff + *trackPtr);
    *(s32 *)((s8 *)entry1 + 0x98) &= ~0x200;
    modeByte = mode & 0xFF;
    entry2 = (void *)(slotOff + *trackPtr);
    *(s32 *)((s8 *)entry2 + 0x98) &= ~4;
    *(s8 *)((s8 *)entry0 + 0x20) = val;
    if (modeByte == 1) {
        entry3 = (void *)(slotOff + *trackPtr);
        *(s32 *)((s8 *)entry3 + 0x98) |= 1;
        *(s8 *)((s8 *)entry0 + 0x21) = 0;
        *(s8 *)((s8 *)entry0 + 0x14) = 1;
        ssSetSeqVol((s16) (track | (slot << 8)), *(u16 *)((s8 *)entry0 + 0x58), *(u16 *)((s8 *)entry0 + 0x5A), 1);
        return;
    }
    if (modeByte == 0) {
        entry4 = (void *)(slot * 0xB0 + *trackPtr);
        *(s32 *)((s8 *)entry4 + 0x98) |= 2;
    }
}
