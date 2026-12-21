s32 computeClut(s32 arg0, s32 arg1);
void addPrimitive(void *arg0, void *arg1);
extern u16 g_itemSlotOfs[];
extern u16 g_itemSlotOfsY[];
extern u8 gDrawBufferId[];
extern u8 g_fileCursorRow;
extern s16 g_fileListX;
extern s16 g_fileListY;
extern u8 fileStatusDmode7[];
extern u8 fileStatusDmode12[];

/**
 * Draw the item-list slot sprites on the file screen: one sprite per slot,
 * positioned from the g_itemSlotOfs table, with the row under the cursor
 * brighter than the rest. extraRow adds a ninth slot. Two DR_MODE entries
 * bracket the list, one per display buffer.
 */
void drawItemListSlots(s32 extraRow) {
    s32 cursorRow;
    s32 listX;
    s32 listY;
    void *ot;
    u8 *sp;
    u8 *spY;
    s32 ofs;
    s32 ofs2;
    u32 count;
    u32 cursorOfs;
    u8 *spCol;
    s32 selColor;
    s32 baseColor;

    sp = (u8 *)0x8019BA00;
    listX = g_fileListX;
    listY = g_fileListY;
    ot = (void *)((&gDrawBufferId[0] - 0x23E0) + (gDrawBufferId[0] << 5));
    cursorRow = g_fileCursorRow;
    if (extraRow != 0) {
        g_itemSlotOfsY[0] = 0x4D;
        count = 9;
    } else {
        g_itemSlotOfsY[0] = 0x38;
        count = 8;
    }
    if (gDrawBufferId[0] != 0) {
        sp += 0x14;
    }
    spY = sp + 0xA;
    ofs = count * 4;
    do {
        ofs -= 4;
        count -= 1;
        *(s16 *)(spY - 2) = (s16)(*(u16 *)((u8 *)g_itemSlotOfs + ofs) + listX);
        *(s16 *)spY = (s16)(*(u16 *)((u8 *)g_itemSlotOfsY + ofs) + listY);
        addPrimitive(ot, sp);
        sp += 0x28;
        spY += 0x28;
    } while (count >= 5);
    addPrimitive(ot, (gDrawBufferId[0] * 0xC) + fileStatusDmode7);
    selColor = 0x40;
    baseColor = 0x80;
    spCol = sp + 0xE;
    ofs2 = count * 4;
    cursorOfs = cursorRow * 4;
    do {
        ofs2 -= 4;
        if (ofs2 == (s32)cursorOfs) {
            *(u8 *)(spCol - 0xA) = selColor;
            *(u8 *)(spCol - 9) = selColor;
        } else {
            *(u8 *)(spCol - 0xA) = baseColor;
            *(u8 *)(spCol - 9) = baseColor;
        }
        *(u8 *)(spCol - 8) = baseColor;
        *(s16 *)(spCol - 6) = (s16)(*(u16 *)((u8 *)g_itemSlotOfs + ofs2) + listX);
        *(s16 *)(spCol - 4) = (s16)(*(u16 *)((u8 *)g_itemSlotOfsY + ofs2) + listY);
        *(s16 *)spCol = computeClut(0x100, 0x1EA);
        addPrimitive(ot, sp);
        spCol += 0x28;
        sp += 0x28;
    } while (ofs2 != 0);
    addPrimitive(ot, (gDrawBufferId[0] * 0xC) + fileStatusDmode12);
}
