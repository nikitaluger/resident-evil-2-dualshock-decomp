extern s32 gSvVagAtr;
extern u8 gSvCurrent[];

/**
 * Scans the active voice entries in gSvCurrent and collects every entry whose key range
 * (entry[6]..entry[7]) contains the current key gSvCurrent[2]. Writes each entry's index to arg0 and
 * its u16 id at +0x16 to arg1, returning how many matched; seqNoteOn calls it when a note starts.
 */
s32 collectToneEntriesForKey(s8 *arg0, s8 *arg1) {
    u8 foundCount;
    u8 index;
    u8 *pEntry;
    u8 noteKey;

    foundCount = 0;
    index = 0;
    if (gSvCurrent[0] != 0) {
        do {
            pEntry = (u8 *)((((gSvCurrent[7] << 4) + index) << 5) + gSvVagAtr);
            noteKey = gSvCurrent[2];
            if (pEntry[6] <= noteKey && pEntry[7] >= noteKey) {
                arg1[foundCount] = *(u16 *)(pEntry + 0x16);
                arg0[foundCount++] = index;
            }
            index++;
        } while (index < gSvCurrent[0]);
    }
    return foundCount;
}
