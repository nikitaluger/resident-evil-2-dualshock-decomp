/* identical to initRoomMessageWork in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void parseEspResourceTable(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3);
void buildMessageGlyphs(s32 *arg0, s32 *arg1);
extern s32 *gResDataPtr[];
extern s32 *gResSubPtr[];
extern u8 gResSlotId[];
extern char gEspWorkArray[];
extern void *gRoomWork;

/**
 * Resets the room message and effect state: clears a field of all 96 ESP work entries, frees the
 * room's eight glyph resource slots (8-15) and their pointer-table entries, then loads the room's font
 * data and builds its message glyphs when the room supplies any.
 */
u8 initRoomMessageWork(void) {
    u8 resId;
    u8 moreSlots;
    s32 *pGlyphSrc;
    u32 idx;
    s32 espOffset;

    idx = 0x60;
    espOffset = 0x2E80;
    do {
        espOffset -= 0x7C;
        idx -= 1;
        *(u16 *)((s8 *)&gEspWorkArray[0x18] + espOffset) = 0;
    } while (idx != 0);

    idx = 8;
    do {
        resId = gResSlotId[idx];
        if (resId == 0xFF) {
            idx = 0x10;
        } else {
            gResDataPtr[resId] = (s32 *)-1;
            gResSubPtr[resId] = (s32 *)-1;
            gResSlotId[idx] = 0xFF;
            idx++;
        }
        moreSlots = idx < 0x10;
    } while (moreSlots);

    pGlyphSrc = *(s32 **)((s8 *)gRoomWork + 0x50);
    if ((pGlyphSrc != NULL) && (*pGlyphSrc != -1)) {
        parseEspResourceTable(pGlyphSrc, *(s32 **)((s8 *)gRoomWork + 0x54), pGlyphSrc, 8);
        buildMessageGlyphs(*(s32 **)((s8 *)gRoomWork + 0x5C), *(s32 **)((s8 *)gRoomWork + 0x58));
    }
}
