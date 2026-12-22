extern signed char gStatus;
extern short gStatusFilePosX;
extern signed char gStatusSubRoutine;
extern signed char gStatus_Sub_rtn1;
u32 isFadeDone();
void setCdAsyncSlotEntry();
s32 getCdAsyncSlotStatus();
u32 allocFileTag();
s32 CdRead();
s32 bgSetMode();
s32 setFadeMode();
s32 TaskSleep();
s32 stageSoundEffect();
s32 getPlayerCondition();
s32 statusItemDisp();
s32 drawMenuStatusPrims();
s32 drawStatusWindow();
s32 initWindowFramePrims();
s32 drawWindowFrame();
s32 drawStatusGaugePrims();
s32 drawItemListPanel();
s32 drawEquipSelectionSprites();
s32 statusDrawEcg();
s32 initItemIconPrims();
s32 drawStatusItemPrim();
s32 initFilePagePrims();
s32 drawFilePageNavigation();
s32 Mapping_tim();
extern char D_80011D5C[];
extern u16 gItemDataSectorLo;
extern u8 gItemDataSectorHi;
extern char gCdFsumTable[];
extern s16 gTimVramXCursor;
extern u8 gItemGet;
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern s8 gStatusSelBook;
extern s8 gStatusSelFile;
extern s8 gFileMojiSkipOffset;
extern s8 gFileMojiSkipFlag;
extern s8 gStatusViewMode;
extern s32 fileMojiLoad;
/**
 * Displays the status-screen examine view for an item or file, loading the needed assets and running
 * the appropriate display loop until exit.
 */
void statusExamineView(void) {
    u32 fileInfo;
    s16 *primCtl;
    signed char *status;
    primCtl = &gTimVramXCursor;
    status = &gStatus;
    if ((u8) gItemGet < 0x68U) {
        status[0] = 1;
        gStatusSubRoutine = 2;
        Cd_file_no = 0xAA;
        Cd_Fsize = 0x3000;
        gStatusViewMode = 0;
        Cd_Fsector = (gItemDataSectorHi << 0x10) + gItemDataSectorLo + (gItemGet * 6);
        Cd_Fsum = *(gCdFsumTable + gItemGet);
        CdRead(0xAA, 0x801A0000, 2, D_80011D5C);
        gTimVramXCursor = 0x817;
        Mapping_tim(0x801A0000);
        initItemIconPrims(1);
        initWindowFramePrims(0);
        setFadeMode(0x200, -0x1800, 7, 1);
        do {
            TaskSleep(1);
            drawStatusItemPrim(1);
            drawItemListPanel();
            statusItemDisp();
            drawEquipSelectionSprites();
            statusDrawEcg(getPlayerCondition());
            drawMenuStatusPrims();
            drawStatusWindow();
            drawWindowFrame(0);
            drawStatusGaugePrims();
        } while (isFadeDone(0) == 0);
        return;
    }
    fileInfo = allocFileTag(gItemGet - 0x68);
    gStatusSelBook = (s8) (fileInfo >> 3);
    gStatusSelFile = fileInfo & 7;
    gFileMojiSkipOffset = 0;
    gStatusViewMode = 1;
    gFileMojiSkipFlag = 0;
    setCdAsyncSlotEntry(2, (s32) &fileMojiLoad);
    do {
        TaskSleep(1);
    } while (getCdAsyncSlotStatus(2) != 0);
    primCtl = &gTimVramXCursor;
    *primCtl = 0x917;
    Mapping_tim(0x801A0000);
    *primCtl = 0xA17;
    Mapping_tim(0x801A8220);
    bgSetMode(2, 0);
    initFilePagePrims();
    *(s16 *)((s8 *)status + 0x5C) = 0x138;
    status[0] = 1;
    status[1] = 4;
    status[2] = 3;
    setFadeMode(0x200, -0x1800, 7, 1);
    do {
        TaskSleep(1);
        drawFilePageNavigation();
    } while (isFadeDone(0) == 0);
    stageSoundEffect(0x04080000, 0);
}
