extern u8 D_80011C7C[];
extern u16 gMojiDataSectorLo;
extern u8 gMojiDataSectorHi;
extern u8 gMojiFileTable[];
extern u8 D_800A94B8[];
extern u8 D_800A94BA[];
extern u8 D_800A94BB[];
extern u8 gFileMojiIndexTable[];
extern u8 File_tag_bk[];
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern s8 gStatusSelBook;
extern s8 gStatusSelFile;
extern u8 gFileMojiSkipOffset;
extern u8 gFileMojiSkipFlag;
void releaseCdAsyncSlot(void);
void CdRead(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);

/**
 * Loads the moji/name entry for the file selected in the status screen. It maps the selected book and
 * file to an index in the file-tag table, optionally shifts past a hidden entry, then stores the
 * entry's text position, tag byte and string pointer before issuing the CD read and refreshing the
 * display.
 */
void fileMojiLoad(void) {
    s32 entryOfs;
    s32 textPos;
    s32 nextIdx;
    s32 fileIdx;

    fileIdx = *(gFileMojiIndexTable + *(File_tag_bk + ((gStatusSelBook * 8) + gStatusSelFile)));
    if (gFileMojiSkipFlag != 0) {
        nextIdx = fileIdx + 1;
        fileIdx = nextIdx + gFileMojiSkipOffset;
    }
    entryOfs = fileIdx * 8;
    Cd_file_no = 0xA6;
    textPos = (gMojiDataSectorHi << 0x10) + gMojiDataSectorLo;
    Cd_Fsector = textPos;
    Cd_Fsize = *(s32 *)(gMojiFileTable + entryOfs);
    Cd_Fsum = *(D_800A94BB + entryOfs);
    Cd_Fsector = textPos + ((*(D_800A94BA + entryOfs) << 0x10) + *(u16 *)(D_800A94B8 + entryOfs));
    CdRead(0xA6, 0x801A0000, 3, D_80011C7C);
    releaseCdAsyncSlot();
}
