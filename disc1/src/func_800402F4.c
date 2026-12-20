/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gPlayerStatus;
extern u16 gPlayerLife;
extern s16 D_800CFD5A;

void func_800402F4(s32 arg0) {
    u16 temp_v0;

    temp_v0 = gPlayerLife + arg0;
    gPlayerLife = temp_v0;
    gPlayerStatus &= 0xEFFF;
    if ((s16) temp_v0 > D_800CFD5A) {
        gPlayerLife = (u16) D_800CFD5A;
    }
}


