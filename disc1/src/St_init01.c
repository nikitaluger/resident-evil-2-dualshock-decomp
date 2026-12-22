s32 CdRead(s32, s32, s32, void *);
s32 setFadeMode(s32, s32, s32, s32);
s32 isFadeDone(s32);
s32 TaskSleep(s32);
s32 drawItemName(s32, s32, s32, s32);
s32 loadImageTile(s32, s32, s32);
s32 initIboxPrimitives(void);
s32 renderItemBoxScreen(void);
s32 statusItemDisp(void);
s32 drawItemListCursor(s32);
s32 drawStatusWindow(void);
s32 drawItemListPanel(void);
s32 drawEquipSelectionSprites(void);
s32 initDrawModePrim(s32 *, s32, s32, s32, s32);
extern char D_80011D34[];
extern u8 gGame[];
extern u8 D_800D0428[];
extern u8 gItemBoxWork[];
extern s16 gIboxCursorColor;
extern u8 gStatus[];
extern s8 gStatusSubRoutine;
extern u8 gHikidashiItemObjNo;
extern u8 gItemBoxSel;
extern s8 gStatusIboxScrollOffset;
extern s16 gIboxCursorDir;

/**
 * Initializes status-screen state, loads item graphics from CD, and runs the status-screen update/draw
 * loop until the screen transition completes.
 */
void St_init01(void) {
    u8 itemId;
    u8 slotItemId;
    s32 i;
    u8 *game;
    u8 *status;
    u8 *slotPtr;

    CdRead(0xA9, 0x8019C000, 0, D_80011D34);
    status = gStatus;
    status[0] = 1;
    gStatusSubRoutine = 3;
    gStatusIboxScrollOffset = 0;
    gItemBoxSel = 0;
    i = 5;
    initIboxPrimitives();
    game = gGame;
    initDrawModePrim((s32 *) (status + 0xFE8), 0, 0, (D_800D0428[gHikidashiItemObjNo * 0x1F8] & 0xF) | 0x80, 0);
    initDrawModePrim((s32 *) (status + 0xFF4), 0, 0, (D_800D0428[gHikidashiItemObjNo * 0x1F8] & 0xF) | 0x80, 0);
    slotPtr = game + gItemBoxSel * 4;
    itemId = slotPtr[0x8880];
    loadImageTile(7, itemId, (itemId * 0x4B0) + 0x8019C000);
    gIboxCursorColor = 1;
    gIboxCursorDir = 0;
    game = gGame;
    do {
        i -= 1;
        slotPtr = game + ((status[0x24] + i) & 0x3F) * 4;
        slotItemId = slotPtr[0x8880];
        loadImageTile((i * 3 + 10), slotItemId, (slotItemId * 0x4B0) + 0x8019C000);
    } while (i != 0);
    setFadeMode(0x200, -0x1800, 7, 1);
    do {
        TaskSleep(1);
        renderItemBoxScreen();
        drawItemListPanel();
        statusItemDisp();
        drawEquipSelectionSprites();
        drawStatusWindow();
        slotPtr = game + status[0xC] * 4;
        drawItemName(0x10, 0xAF, 2, slotPtr[0x8854]);
        slotPtr = game + status[0xC] * 4;
        drawItemListCursor(slotPtr[0x8856]);
    } while (isFadeDone(0) == 0);
}
