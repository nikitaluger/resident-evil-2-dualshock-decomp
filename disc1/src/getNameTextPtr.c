extern char gSystemFlg[];
extern u8 gItemEventFlagTbl[];
extern u16 gItemNameEventOffsetW[];
extern u16 gItemNameOffsetW[];
extern u16 gItemNameEventOffset[];
extern u16 gItemNameOffset[];
extern u8 gItemNameTextAlt[];
extern u8 gItemNameText[];

s32 isEventFlagSet(void *, u32);

/**
 * Returns a pointer to the display-name text for an item, selecting between two text banks by system
 * mode and using an alternate name when the item's event flag is set.
 */
void *getNameTextPtr(s32 itemId) {
    u16 textOffset;
    u32 eventFlag;

    eventFlag = gItemEventFlagTbl[(itemId & 0xFF) * 8];
    if ((*(s32 *)gSystemFlg & 0x840) == 0x40) {
        if ((eventFlag != 0) && (isEventFlagSet(gSystemFlg + 0x4D78, eventFlag) != 0)) {
            return gItemNameTextAlt + gItemNameEventOffsetW[eventFlag];
        }
        return gItemNameTextAlt + gItemNameOffsetW[itemId & 0xFF];
    }
    if ((eventFlag != 0) && (isEventFlagSet(gSystemFlg + 0x4D78, eventFlag) != 0)) {
        textOffset = gItemNameEventOffset[eventFlag];
    } else {
        textOffset = gItemNameOffset[itemId & 0xFF];
    }
    return gItemNameText + textOffset;
}
