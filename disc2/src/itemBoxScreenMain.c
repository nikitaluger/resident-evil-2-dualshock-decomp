/* identical to St_init01 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 cdReadSectors(s32, s32, s32, void *);
s32 fadeSet(s32, s32, s32, s32);
s32 fadeGetStatus(s32);
s32 taskSleep(s32);
s32 drawItemName(s32, s32, s32, s32);
s32 setupItemIcon(s32, s32, s32);
s32 initItemBoxPrimitives(void);
s32 drawItemBoxScreen(void);
s32 drawStatusItemQuantities(void);
s32 drawItemCursor(s32);
s32 drawStatusScreenQuad(void);
s32 drawItemList(void);
s32 drawEquipSelectionSprites(void);
s32 setDrawMode(s32 *, s32, s32, s32, s32);
extern char D_80011D34[];
extern u8 gGpuWork[];
extern u8 D_800D03E0[];
extern u8 D_800D4A20[];
extern s16 g_itemBoxHighlightPulse;
extern u8 gStatusWork[];
extern s8 gItemGetSequenceStep;
extern u8 D_800D5BBC;
extern u8 D_800D5BCC;
extern s8 D_800D5BCD;
extern s16 g_itemBoxHighlightDir;

/**
 * Runs the item box screen: streams the ITEM_ALL item data from the CD into its work buffer, primes
 * the item box primitives and draw modes, loads the icons of the visible items and fades in, then
 * loops drawing the item list, status, item quantities and equipment sprites until the fade-out
 * completes.
 */
void itemBoxScreenMain(void) {
    u8 itemNo;
    u8 itemNo2;
    s32 i;
    u8 *pGame;
    u8 *pFile;
    u8 *pItem;

    cdReadSectors(0xA9, 0x8019C000, 0, D_80011D34);
    pFile = gStatusWork;
    pFile[0] = 1;
    gItemGetSequenceStep = 3;
    D_800D5BCD = 0;
    D_800D5BCC = 0;
    i = 5;
    initItemBoxPrimitives();
    pGame = gGpuWork;
    setDrawMode((s32 *) (pFile + 0xFE8), 0, 0, (D_800D03E0[D_800D5BBC * 0x1F8] & 0xF) | 0x80, 0);
    setDrawMode((s32 *) (pFile + 0xFF4), 0, 0, (D_800D03E0[D_800D5BBC * 0x1F8] & 0xF) | 0x80, 0);
    pItem = pGame + D_800D5BCC * 4;
    itemNo = pItem[0x8880];
    setupItemIcon(7, itemNo, (itemNo * 0x4B0) + 0x8019C000);
    g_itemBoxHighlightPulse = 1;
    g_itemBoxHighlightDir = 0;
    pGame = gGpuWork;
    do {
        i -= 1;
        pItem = pGame + ((pFile[0x24] + i) & 0x3F) * 4;
        itemNo2 = pItem[0x8880];
        setupItemIcon((i * 3 + 10), itemNo2, (itemNo2 * 0x4B0) + 0x8019C000);
    } while (i != 0);
    fadeSet(0x200, -0x1800, 7, 1);
    do {
        taskSleep(1);
        drawItemBoxScreen();
        drawItemList();
        drawStatusItemQuantities();
        drawEquipSelectionSprites();
        drawStatusScreenQuad();
        pItem = pGame + pFile[0xC] * 4;
        drawItemName(0x10, 0xAF, 2, pItem[0x8854]);
        pItem = pGame + pFile[0xC] * 4;
        drawItemCursor(pItem[0x8856]);
    } while (fadeGetStatus(0) == 0);
}
