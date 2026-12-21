/* identical to drawItemName in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 checkBitFlag();
void drawItemNameSprite();
extern u8 gItemNameIdTable[];
extern char D_800D48A4[];

/**
 * Draws an item name sprite, switching to an alternate name variant when the item's name-flag bit is
 * set in the save/flag table.
 */
void drawItemName(s32 posX, s32 posY, s32 attr, s32 itemId) {
    s32 altNameFlag;
    s32 flags;

    altNameFlag = gItemNameIdTable[itemId * 8] & 0xF;
    attr |= 0x4000;
    if ((altNameFlag != 0) && (checkBitFlag(&D_800D48A4, altNameFlag) != 0)) {
        drawItemNameSprite(posX, posY, attr, altNameFlag + 0x81);
    } else {
        drawItemNameSprite(posX, posY, attr, itemId);
    }
}
