/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_80088E44(s32, s32, s32); /* matched callee */
extern s32 D_800CBC24;
extern s16 D_800D4C64;
extern s32 D_800D4C68;
extern s32 D_800D5218;
extern s32 D_800D521C;
extern s32 D_800D6C38;
extern s32 D_800D7850;
extern s32 D_800EAD74;

void func_80088C04(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80088E44(1, arg1, arg2);
    D_800EAD74 = 0;
    D_800D5218 = arg3;
    D_800D4C68 = arg0 & 1;
    D_800D7850 = 0;
    D_800D6C38 = 0;
    D_800D4C64 = 0;
    D_800CBC24 = 0;
    D_800D521C = arg4;
}
