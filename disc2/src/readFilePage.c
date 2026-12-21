/* identical to func_8006D444 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_cdReadMsgFileEtc[];
extern u16 gCdFileA6PosLo;
extern u8 gCdFileA6PosHi;
extern u8 gFilePageSize[];
extern u8 gFilePagePosLo[];
extern u8 gFilePagePosHi[];
extern u8 gFilePageChk[];
extern u8 gFilePageStart[];
extern u8 g_fileSlot[];
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern s8 g_fileSelBook;
extern s8 g_fileSelFile;
extern u8 g_filePageNo;
extern u8 g_fileReadFlag;
void taskExit(void);
void cdReadSectors(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);

/**
 * Reads one page of a file-viewer document from CD: maps the selected book/file slot to its document
 * id, picks that page's descriptor (byte size, sector offset inside the data track and expected
 * checksum), fills the CD ring record and starts the transfer into the TIM load buffer, then exits the
 * task.
 */
void readFilePage(void) {
    s32 pageOffset;
    s32 filePos;
    s32 nextPage;
    s32 pageIndex;

    pageIndex = *(gFilePageStart + *(g_fileSlot + ((g_fileSelBook * 8) + g_fileSelFile)));
    if (g_fileReadFlag != 0) {
        nextPage = pageIndex + 1;
        pageIndex = nextPage + g_filePageNo;
    }
    pageOffset = pageIndex * 8;
    gCdReadFileNo = 0xA6;
    filePos = (gCdFileA6PosHi << 0x10) + gCdFileA6PosLo;
    gCdReadPos = filePos;
    gCdReadSize = *(s32 *)(gFilePageSize + pageOffset);
    gCdReadCheck = *(gFilePageChk + pageOffset);
    gCdReadPos = filePos + ((*(gFilePagePosHi + pageOffset) << 0x10) + *(u16 *)(gFilePagePosLo + pageOffset));
    cdReadSectors(0xA6, 0x801A0000, 3, g_cdReadMsgFileEtc);
    taskExit();
}
