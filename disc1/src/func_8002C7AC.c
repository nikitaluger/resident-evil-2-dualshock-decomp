/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 getRoomCut();                                /* extern */
extern s32 D_800CE33C;
extern s8 D_800CFBF2;

void func_8002C7AC(s8 arg0) {
    D_800CFBF2 = arg0;
    D_800CE33C = getRoomCut();
}
