/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800CBC2C;
extern s32 D_800E8990;

void func_80098754(s32 arg0) {
    u16 tmp = *(volatile u16 *)0x1F801120;
    D_800E8990 = arg0;
    D_800CBC2C = tmp;
}
