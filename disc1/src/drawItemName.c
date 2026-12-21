s32 isEventFlagSet();
void drawItemNameGlyphs();
extern u8 gItemEventFlagTbl[];
extern char gItemEventFlags[];

/**
 * Draws an item's name glyphs at (posX, posY) with the given attributes. If the
 * item's record names an event flag that is set, it draws the alternate glyph
 * (flag bit + 0x81) instead of the item's own glyph id.
 */
void drawItemName(s32 posX, s32 posY, s32 attr, s32 itemId) {
    s32 flagBit;

    flagBit = gItemEventFlagTbl[itemId * 8] & 0xF;
    attr |= 0x4000;
    if ((flagBit != 0) && (isEventFlagSet(&gItemEventFlags, flagBit) != 0)) {
        drawItemNameGlyphs(posX, posY, attr, flagBit + 0x81);
    } else {
        drawItemNameGlyphs(posX, posY, attr, itemId);
    }
}
