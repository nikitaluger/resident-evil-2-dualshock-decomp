extern u8 gMessItemId;
extern u8 gItemGet;
extern s32 pAot_data;
extern s32 D_800EAD94;
extern s32 gSystemFlg;
extern s32 gStatusFlags;
extern s32 gStopFlags;
extern s8 D_800CFBFD;
extern s8 D_800CFBFE;
extern s8 St_type;
extern s8 gDoorDemoFlg;
extern s32 gStopFlagsBak;

u32 func_80051884(u8 *pItem) {
    gItemGet = gMessItemId = *pItem;
    pAot_data = D_800EAD94;
    if ((gSystemFlg & 0x40) != 0 && gMessItemId == 0x1E) {
        *(s16 *)(pItem + 2) = 2;
    }
    if ((pItem[7] & 1) != 0) {
        D_800CFBFD = 6;
        D_800CFBFE = 0;
        return 1;
    }
    St_type = 2;
    gDoorDemoFlg = 1;
    gStopFlagsBak = gStopFlags;
    gStatusFlags |= 0x8000;
    return 0;
}
