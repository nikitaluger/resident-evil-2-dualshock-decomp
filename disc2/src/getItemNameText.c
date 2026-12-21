/* identical to func_80030B9C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gSysFlag[];
extern u8 gItemNameIdTable[];
extern u16 gItemNameAltOfsById[];
extern u16 gItemNameAltOfs[];
extern u16 gItemNameOfsById[];
extern u16 gItemNameOfs[];
extern u8 gItemNameTextAlt[];
extern u8 gItemNameText[];

s32 checkBitFlag(void *, u32);

/**
 * Returns the encoded name string for an item id. It looks the item's name id up in the item table,
 * then picks an offset from the font tables: when the system flags select the alternate font it uses
 * the per-name-id or per-item alternate offsets, otherwise the normal-font ones, and returns a pointer
 * into that text.
 */
void *getItemNameText(s32 itemId) {
    u16 nameOfs;
    u32 nameId;

    nameId = gItemNameIdTable[(itemId & 0xFF) * 8];
    if ((*(s32 *)gSysFlag & 0x840) == 0x40) {
        if ((nameId != 0) && (checkBitFlag(gSysFlag + 0x4D78, nameId) != 0)) {
            return gItemNameTextAlt + gItemNameAltOfsById[nameId];
        }
        return gItemNameTextAlt + gItemNameAltOfs[itemId & 0xFF];
    }
    if ((nameId != 0) && (checkBitFlag(gSysFlag + 0x4D78, nameId) != 0)) {
        nameOfs = gItemNameOfsById[nameId];
    } else {
        nameOfs = gItemNameOfs[itemId & 0xFF];
    }
    return gItemNameText + nameOfs;
}
