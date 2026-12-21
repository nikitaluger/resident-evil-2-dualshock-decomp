extern u8 gCcPartsNum[];
void applyPartsClut(u32 arg0, u8 *arg1);
void setCcTexturePage(u32 arg0, u8 *arg1);

/**
 * Walks the active CC parts and starts each part's CLUT or texture-page animation: a part whose flag
 * byte has 0x80 goes to applyPartsClut, one with 0x40 goes to setCcTexturePage. gCcPartsNum holds the
 * part count and the parts are 0x4C bytes apart starting at gCcWork.
 */
void setupModelColors(void) {
    volatile s32 Rsv[2];
    u32 partCount;
    u32 partIndex;
    u8 *pPart;
    u8 partFlags;
    u8 *pPartsNum;

    pPartsNum = gCcPartsNum;
    partCount = *pPartsNum;
    partIndex = 0;
    if (partCount != 0) {
        pPart = pPartsNum - 0x8EA;
        do {
            partFlags = *pPart;
            if ((partFlags & 0x80) != 0) {
                applyPartsClut(partIndex, pPart);
            } else if ((partFlags & 0x40) != 0) {
                setCcTexturePage(partIndex, pPart);
            }
            partIndex++;
            pPart += 0x4C;
        } while (partIndex < partCount);
    }
}
