/* identical to func_80088C04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_80088DFC(s32, s32, s32); /* matched callee */
extern s32 D_800CBBDC;
extern s16 D_800D4C1C;
extern s32 D_800D4C20;
extern s32 D_800D51D0;
extern s32 D_800D51D4;
extern s32 D_800D6BF0;
extern s32 D_800D7808;
extern s32 D_800EAD2C;

void func_80088BBC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80088DFC(1, arg1, arg2);
    D_800EAD2C = 0;
    D_800D51D0 = arg3;
    D_800D4C20 = arg0 & 1;
    D_800D7808 = 0;
    D_800D6BF0 = 0;
    D_800D4C1C = 0;
    D_800CBBDC = 0;
    D_800D51D4 = arg4;
}
