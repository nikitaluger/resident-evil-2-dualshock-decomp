extern u8 D_80011C7C[];
extern u16 D_80098DD8;
extern u8 D_80098DDA;
extern u8 D_800A94B4[];
extern u8 D_800A94B8[];
extern u8 D_800A94BA[];
extern u8 D_800A94BB[];
extern u8 D_800A9AD0[];
extern u8 File_tag_bk[];
extern s32 D_800D5308;
extern s32 D_800D5314;
extern s16 D_800D531C;
extern u8 D_800D531E;
extern s8 gStatusSelBook;
extern s8 gStatusSelFile;
extern u8 D_800D5C03;
extern u8 D_800D5C05;
void func_80031FE4(void);
void CdRead(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);

void file_moji_load(void) {
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v0;
    s32 var_a0;

    var_a0 = *(D_800A9AD0 + *(File_tag_bk + ((gStatusSelBook * 8) + gStatusSelFile)));
    if (D_800D5C05 != 0) {
        temp_v0 = var_a0 + 1;
        var_a0 = temp_v0 + D_800D5C03;
    }
    temp_a0 = var_a0 * 8;
    D_800D531C = 0xA6;
    temp_v1 = (D_80098DDA << 0x10) + D_80098DD8;
    D_800D5314 = temp_v1;
    D_800D5308 = *(s32 *)(D_800A94B4 + temp_a0);
    D_800D531E = *(D_800A94BB + temp_a0);
    D_800D5314 = temp_v1 + ((*(D_800A94BA + temp_a0) << 0x10) + *(u16 *)(D_800A94B8 + temp_a0));
    CdRead(0xA6, 0x801A0000, 3, D_80011C7C);
    func_80031FE4();
}
