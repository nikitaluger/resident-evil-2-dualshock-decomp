typedef struct {
    u8 mainRtn;      /* 0x00: status-screen main routine */
    u8 pad1[0xB];
    u8 icursolMain;  /* 0x0C: selected inventory slot */
} FileStatus;

typedef struct {
    volatile s32 flags;      /* 0x00: status-screen flags */
    u8 pad1[0x4C5C - 4];
    u8 itemFlags4C5C;        /* 0x4C5C: bit sets of owned/equipped items */
    u8 pad2[0x4C7C - 0x4C5D];
    u8 itemFlags4C7C;        /* 0x4C7C */
    u8 pad3[0x4D04 - 0x4C7D];
    u8 itemFlags4D04;        /* 0x4D04 */
    u8 pad4[0x4D34 - 0x4D05];
    u8 itemFlags4D34;        /* 0x4D34 */
} StatusWork;

typedef struct {
    s16 v;
} StatusMode;

extern FileStatus g_statusScreenWork;
extern vu8 gItemGetSequenceStep;
extern vu8 D_800D5BCE;
extern vu8 D_800D5BCF;
extern StatusMode D_800AA160[];
extern StatusWork gStatusFlag;
extern u8 g_itemIdBySlot[];
extern u8 g_itemCursorBySlot[];

s32 checkBitFlag(s32 arg0, u32 arg1);
void fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fadeGetStatus(s32 arg0);
void taskSleep(s32 arg0);
void drawItemList(void);
void drawStatusItemQuantities(void);
void drawEquipSelectionSprites(void);
s32 getEcgState(void);
void drawStatusEcg(s32 arg0);
void drawStatusSelectionCursor(void);
void drawStatusScreenQuad(void);
void drawStatusItemGrid(void);
void drawItemName(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void drawItemCursor(u8 arg0);

/** Runs the item/status screen: sets up the screen state, chooses the status
 *  mode from the inventory item flags, starts the fade, then redraws the item
 *  list, quantities, equipment, ECG, selection cursor and grid every frame
 *  until the fade-out has finished. */
void drawStatusScreen(void) {
    FileStatus *pFileStatus;
    StatusWork *pStatus;
    StatusMode *pStatusMode;
    u8 *pItemFlags;

    pFileStatus = &g_statusScreenWork;
    pFileStatus->mainRtn = 1;
    gItemGetSequenceStep = 3;
    D_800D5BCE = 0;
    D_800D5BCF = 0;
    pStatus = &gStatusFlag;
    if (pStatus->flags & 0x04000000) {
        pStatusMode = D_800AA160;
        pStatusMode->v = 2;
        if (checkBitFlag((s32)&pStatus->itemFlags4C7C, 0) != 0) {
            pStatusMode->v = 4;
        }
        pItemFlags = &pStatus->itemFlags4D34;
        if (checkBitFlag((s32)pItemFlags, 0x40) != 0) {
            pStatusMode->v = 6;
        }
        if (checkBitFlag((s32)pItemFlags, 0x4F) != 0) {
            pStatusMode->v = 9;
        }
        if (checkBitFlag((s32)&pStatus->itemFlags4D04, 0x2B) != 0) {
            pStatusMode->v = 0xA;
        }
        if (checkBitFlag((s32)&pStatus->itemFlags4C5C, 0x43) != 0) {
            pStatusMode->v = 0xE;
        }
    }
    fadeSet(0x200, -0x1800, 7, 1);
    __repair_rows: {
        taskSleep(1);
        drawItemList();
        drawStatusItemQuantities();
        drawEquipSelectionSprites();
        drawStatusEcg(getEcgState());
        drawStatusSelectionCursor();
        drawStatusScreenQuad();
        drawStatusItemGrid();
        drawItemName(0x10, 0xAF, 2, g_itemIdBySlot[pFileStatus->icursolMain * 4]);
        drawItemCursor(g_itemCursorBySlot[pFileStatus->icursolMain * 4]);
    }
if (fadeGetStatus(0) == 0) goto __repair_rows;
}
