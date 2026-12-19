/* identical to func_8006D444 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_80011C7C[];
extern u16 D_80098D90;
extern u8 D_80098D92;
extern u8 D_800A9470[];
extern u8 D_800A9474[];
extern u8 D_800A9476[];
extern u8 D_800A9477[];
extern u8 D_800A9A8C[];
extern u8 D_800D4B20[];
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
extern s8 D_800D5BB9;
extern s8 D_800D5BBA;
extern u8 D_800D5BBB;
extern u8 D_800D5BBD;
void func_80032000(void);
void func_80012FB8(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);

void func_8006D3FC(void) {
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v0;
    s32 var_a0;

    var_a0 = *(D_800A9A8C + *(D_800D4B20 + ((D_800D5BB9 * 8) + D_800D5BBA)));
    if (D_800D5BBD != 0) {
        temp_v0 = var_a0 + 1;
        var_a0 = temp_v0 + D_800D5BBB;
    }
    temp_a0 = var_a0 * 8;
    D_800D52D4 = 0xA6;
    temp_v1 = (D_80098D92 << 0x10) + D_80098D90;
    D_800D52CC = temp_v1;
    D_800D52C0 = *(s32 *)(D_800A9470 + temp_a0);
    D_800D52D6 = *(D_800A9477 + temp_a0);
    D_800D52CC = temp_v1 + ((*(D_800A9476 + temp_a0) << 0x10) + *(u16 *)(D_800A9474 + temp_a0));
    func_80012FB8(0xA6, 0x801A0000, 3, D_80011C7C);
    func_80032000();
}
