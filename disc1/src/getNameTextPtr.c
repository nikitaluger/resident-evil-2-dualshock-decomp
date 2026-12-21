extern char gSystemFlg[];
extern u8 gItemEventFlagTbl[];
extern u16 D_8009ECAE[];
extern u16 D_8009EBAC[];
extern u16 D_8009E53A[];
extern u16 D_8009E438[];
extern u8 D_8009E550[];
extern u8 D_8009DF3C[];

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
            return D_8009E550 + D_8009ECAE[eventFlag];
        }
        return D_8009E550 + D_8009EBAC[itemId & 0xFF];
    }
    if ((eventFlag != 0) && (isEventFlagSet(gSystemFlg + 0x4D78, eventFlag) != 0)) {
        textOffset = D_8009E53A[eventFlag];
    } else {
        textOffset = D_8009E438[itemId & 0xFF];
    }
    return D_8009DF3C + textOffset;
}
