/* identical to func_80071BA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern signed char g_statusScreenWork;
extern short D_800D5C4C;
extern signed char gItemGetSequenceStep;
extern signed char g_fileListY;
u32 fadeGetStatus();
void func_80031F88();
s32 getTaskStatus();
u32 allocFileSlot();
s32 cdReadSectors();
s32 bgSetMode();
s32 fadeSet();
s32 taskSleep();
s32 soundEffect();
s32 getEcgState();
s32 drawStatusItemQuantities();
s32 drawStatusSelectionCursor();
s32 drawStatusScreenQuad();
s32 initWindowFramePrims();
s32 drawStatusWindowFrame();
s32 drawStatusItemGrid();
s32 drawItemList();
s32 drawEquipSelectionSprites();
s32 drawStatusEcg();
s32 initItemIconSprites();
s32 drawStatusItemPrim();
s32 initFilePagePrims();
s32 drawFilePageView();
s32 loadTimImage();
extern char D_80011D5C[];
extern u16 gSceItemDataBase;
extern u8 gSceItemDataBank;
extern char gSceItemChecksumTable[];
extern s16 gSpriteTexPage;
extern u8 gCurPickedItem;
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern s8 g_fileSelBook;
extern s8 g_fileSelFile;
extern s8 g_filePageNo;
extern s8 g_fileReadFlag;
extern s8 gFileViewerFlag;
extern s32 readFilePage;
/**
 * Opens the selected entry of the file/status screen: for an item it loads the item icon texture and
 * fades in the status screen (ECG, item list, quantities, cursor); for a document it allocates a file
 * slot, reads the page data through a CD task, loads the page textures, switches the background and
 * fades in the file page viewer.
 */
void openFileScreenEntry(void) {
    u32 slot;
    s16 *pTpage;
    signed char *pSt;
    pTpage = &gSpriteTexPage;
    pSt = &g_statusScreenWork;
    if ((u8) gCurPickedItem < 0x68U) {
        pSt[0] = 1;
        gItemGetSequenceStep = 2;
        gCdReadFileNo = 0xAA;
        gCdReadSize = 0x3000;
        gFileViewerFlag = 0;
        gCdReadPos = (gSceItemDataBank << 0x10) + gSceItemDataBase + (gCurPickedItem * 6);
        gCdReadCheck = *(gSceItemChecksumTable + gCurPickedItem);
        cdReadSectors(0xAA, 0x801A0000, 2, D_80011D5C);
        gSpriteTexPage = 0x817;
        loadTimImage(0x801A0000);
        initItemIconSprites(1);
        initWindowFramePrims(0);
        fadeSet(0x200, -0x1800, 7, 1);
        do {
            taskSleep(1);
            drawStatusItemPrim(1);
            drawItemList();
            drawStatusItemQuantities();
            drawEquipSelectionSprites();
            drawStatusEcg(getEcgState());
            drawStatusSelectionCursor();
            drawStatusScreenQuad();
            drawStatusWindowFrame(0);
            drawStatusItemGrid();
        } while (fadeGetStatus(0) == 0);
        return;
    }
    slot = allocFileSlot(gCurPickedItem - 0x68);
    g_fileSelBook = (s8) (slot >> 3);
    g_fileSelFile = slot & 7;
    g_filePageNo = 0;
    gFileViewerFlag = 1;
    g_fileReadFlag = 0;
    func_80031F88(2, (s32) &readFilePage);
    do {
        taskSleep(1);
    } while (getTaskStatus(2) != 0);
    pTpage = &gSpriteTexPage;
    *pTpage = 0x917;
    loadTimImage(0x801A0000);
    *pTpage = 0xA17;
    loadTimImage(0x801A8220);
    bgSetMode(2, 0);
    initFilePagePrims();
    *(s16 *)((s8 *)pSt + 0x5C) = 0x138;
    pSt[0] = 1;
    pSt[1] = 4;
    pSt[2] = 3;
    fadeSet(0x200, -0x1800, 7, 1);
    do {
        taskSleep(1);
        drawFilePageView();
    } while (fadeGetStatus(0) == 0);
    soundEffect(0x04080000, 0);
}
