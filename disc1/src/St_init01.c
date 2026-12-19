s32 CdRead(s32, s32, s32, void *);
s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C350(s32);
s32 TaskSleep(s32);
s32 func_800693D0(s32, s32, s32, s32);
s32 func_80069C40(s32, s32, s32);
s32 initIboxPrimitives(void);
s32 func_800710DC(void);
s32 statusItemDisp(void);
s32 drawItemListCursor(s32);
s32 func_80073ED0(void);
s32 drawItemListPanel(void);
s32 drawEquipSelectionSprites(void);
s32 func_800912AC(s32 *, s32, s32, s32, s32);
extern char D_80011D34[];
extern u8 gGame[];
extern u8 D_800D0428[];
extern u8 D_800D4A68[];
extern s16 D_800D4CD0;
extern u8 gStatus[];
extern s8 gStatus_Sub_rtn0;
extern u8 D_800D5C04;
extern u8 D_800D5C14;
extern s8 D_800D5C15;
extern s16 D_800D766C;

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
    gStatus_Sub_rtn0 = 3;
    D_800D5C15 = 0;
    D_800D5C14 = 0;
    i = 5;
    initIboxPrimitives();
    game = gGame;
    func_800912AC((s32 *) (status + 0xFE8), 0, 0, (D_800D0428[D_800D5C04 * 0x1F8] & 0xF) | 0x80, 0);
    func_800912AC((s32 *) (status + 0xFF4), 0, 0, (D_800D0428[D_800D5C04 * 0x1F8] & 0xF) | 0x80, 0);
    slotPtr = game + D_800D5C14 * 4;
    itemId = slotPtr[0x8880];
    func_80069C40(7, itemId, (itemId * 0x4B0) + 0x8019C000);
    D_800D4CD0 = 1;
    D_800D766C = 0;
    game = gGame;
    do {
        i -= 1;
        slotPtr = game + ((status[0x24] + i) & 0x3F) * 4;
        slotItemId = slotPtr[0x8880];
        func_80069C40((i * 3 + 10), slotItemId, (slotItemId * 0x4B0) + 0x8019C000);
    } while (i != 0);
    func_8002C1A0(0x200, -0x1800, 7, 1);
    do {
        TaskSleep(1);
        func_800710DC();
        drawItemListPanel();
        statusItemDisp();
        drawEquipSelectionSprites();
        func_80073ED0();
        slotPtr = game + status[0xC] * 4;
        func_800693D0(0x10, 0xAF, 2, slotPtr[0x8854]);
        slotPtr = game + status[0xC] * 4;
        drawItemListCursor(slotPtr[0x8856]);
    } while (func_8002C350(0) == 0);
}
