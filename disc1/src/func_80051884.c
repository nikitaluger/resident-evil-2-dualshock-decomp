extern u8 gMessItemId;
extern u8 D_800D4231;
extern s32 D_800CE5D8;
extern s32 D_800EAD94;
extern s32 gSystemFlg;
extern s32 gStatusFlags;
extern s32 gStopFlags;
extern s8 D_800CFBFD;
extern s8 D_800CFBFE;
extern s8 St_type;
extern s8 D_800DF348;
extern s32 D_800DF38C;

u32 func_80051884(u8 *pItem) {
    D_800D4231 = gMessItemId = *pItem;
    D_800CE5D8 = D_800EAD94;
    if ((gSystemFlg & 0x40) != 0 && gMessItemId == 0x1E) {
        *(s16 *)(pItem + 2) = 2;
    }
    if ((pItem[7] & 1) != 0) {
        D_800CFBFD = 6;
        D_800CFBFE = 0;
        return 1;
    }
    St_type = 2;
    D_800DF348 = 1;
    D_800DF38C = gStopFlags;
    gStatusFlags |= 0x8000;
    return 0;
}
