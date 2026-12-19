/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_80076A28(s32 *, s32); /* matched callee */
extern s32 D_800CE2B4;
extern s32 D_800CE2D8;
extern s32 gSystemFlg;
extern s32 gStatusFlags;
extern u8 D_800D46B2;
extern s16 D_800D4822;
extern s16 D_800D4824;
extern s16 D_800DFC1C;
extern s16 D_800DFC68;
extern s16 D_800DFCB4;
extern s16 D_800DFD00;
extern u8 D_800DFD56;
extern s8 D_800E873C;

void func_8002C610(void) {
    func_80076A28(&gStatusFlags, 0x1419);
    D_800DFC1C = -1;
    D_800DFC68 = -1;
    D_800DFCB4 = -1;
    D_800DFD00 = -1;
    D_800D4824 = -1;
    D_800D4822 = -1;
    D_800CE2B4 = 0xFFFF0000;
    D_800CE2D8 = 0xFFFF0000;
    D_800E873C = 0;
    gSystemFlg &= 0x010008D9;
    D_800D46B2 = D_800DFD56;
}
