/* identical to func_80078B80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80079118(void);
void func_80079144(void);
extern u8 *D_800AB1D8;
extern volatile s32 *D_800AB1DC;
extern volatile s32 *D_800AB1E0;
extern volatile s32 *D_800AB1E4;
extern s32 D_800AB228;

void func_80078B38(s32 arg0, s16 arg1, s32 arg2) {
    *(volatile s16 *)((u8 *)D_800AB1D8 + 0x1A6) = arg1;
    func_80079144();
    *(volatile u16 *)((u8 *)D_800AB1D8 + 0x1AA) = (u16)(*(volatile u16 *)((u8 *)D_800AB1D8 + 0x1AA) | 0x30);
    func_80079144();
    func_80079118();
    *D_800AB1DC = arg0;
    *D_800AB1E0 = (arg2 << 0x10) | 0x10;
    D_800AB228 = 1;
    *D_800AB1E4 = 0x01000200;
}
