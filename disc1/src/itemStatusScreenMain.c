typedef struct {
    u8 f0;
    u8 pad1[0xB];
    u8 fC;
} S_D_800D5BF0;

typedef struct {
    volatile s32 f0;
    u8 pad1[0x4C5C - 4];
    u8 f4C5C;
    u8 pad2[0x4C7C - 0x4C5D];
    u8 f4C7C;
    u8 pad3[0x4D04 - 0x4C7D];
    u8 f4D04;
    u8 pad4[0x4D34 - 0x4D05];
    u8 f4D34;
} S_D_800CFBD8;

typedef struct {
    s16 v;
} S_D_800AA1A0;

extern struct S_D_800D5BF0 gStatus;
extern vu8 gStatusSubRoutine;
extern vu8 D_800D5C16;
extern vu8 D_800D5C17;
extern struct S_D_800AA1A0 gStatusScreenMenuKind[];
extern struct S_D_800CFBD8 gGameStatusFlags;
extern u8 Inventory[];
extern u8 gItemSlotSize[];

s32 isEventFlagSet(s32 arg0, u32 arg1);
void setFadeMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 isFadeDone(s32 arg0);
void TaskSleep(s32 arg0);
void drawItemListPanel(void);
void statusItemDisp(void);
void drawEquipSelectionSprites(void);
s32 getPlayerCondition(void);
void statusDrawEcg(s32 arg0);
void drawMenuStatusPrims(void);
void drawStatusWindow(void);
void drawStatusGaugePrims(void);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void drawItemListCursor(u8 arg0);

/**
 * Per-frame main loop of the item/status screen: sets the display mode, picks the menu type from the
 * save-data event flags, then draws the item list, character status, ECG and equipment sprites until
 * the screen reports it should close.
 */
void itemStatusScreenMain(void) {
    struct S_D_800D5BF0 *pStatus;
    struct S_D_800CFBD8 *pFlags;
    struct S_D_800AA1A0 *pMenuType;
    u8 *pEventFlags;

    pStatus = &gStatus;
    pStatus->f0 = 1;
    gStatusSubRoutine = 3;
    D_800D5C16 = 0;
    D_800D5C17 = 0;
    pFlags = &gGameStatusFlags;
    if (pFlags->f0 & 0x04000000) {
        pMenuType = gStatusScreenMenuKind;
        pMenuType->v = 2;
        if (isEventFlagSet((s32)&pFlags->f4C7C, 0xF) != 0) {
            pMenuType->v = 3;
        }
        pEventFlags = &pFlags->f4D34;
        if (isEventFlagSet((s32)pEventFlags, 0x40) != 0) {
            pMenuType->v = 5;
        }
        if (isEventFlagSet((s32)pEventFlags, 0x3C) != 0) {
            pMenuType->v = 6;
        }
        if (isEventFlagSet((s32)pEventFlags, 0x4F) != 0) {
            pMenuType->v = 8;
        }
        if (isEventFlagSet((s32)pEventFlags, 0x5A) != 0) {
            pMenuType->v = 9;
        }
        if (isEventFlagSet((s32)pEventFlags, 0x69) != 0) {
            pMenuType->v = 0xB;
        }
        if (isEventFlagSet((s32)&pFlags->f4D04, 0x2B) != 0) {
            pMenuType->v = 0xC;
        }
        if (isEventFlagSet((s32)&pFlags->f4C5C, 0x24) != 0) {
            pMenuType->v = 0xE;
        }
    }
    setFadeMode(0x200, -0x1800, 7, 1);
    __repair_rows: {
        TaskSleep(1);
        drawItemListPanel();
        statusItemDisp();
        drawEquipSelectionSprites();
        statusDrawEcg(getPlayerCondition());
        drawMenuStatusPrims();
        drawStatusWindow();
        drawStatusGaugePrims();
        drawItemName(0x10, 0xAF, 2, Inventory[pStatus->fC * 4]);
        drawItemListCursor(gItemSlotSize[pStatus->fC * 4]);
    }
if (isFadeDone(0) == 0) goto __repair_rows;
}
