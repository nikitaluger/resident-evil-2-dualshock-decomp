extern s32 D_800D4C50[];
extern s16 D_800D4C58;
extern s16 D_800D4C5A;
s32 spuSetReverbModeParam(s32 *arg0);

void func_800810CC(s16 arg0, s16 arg1) {
    s32 temp_v1;
    s32 temp_a2;

    temp_v1 = arg0 * 0x7FFF;
    temp_a2 = arg1 * 0x7FFF;
    D_800D4C50[0] = 6;
    D_800D4C58 = temp_v1 / 127;
    D_800D4C5A = temp_a2 / 127;
    spuSetReverbModeParam(D_800D4C50);
}
