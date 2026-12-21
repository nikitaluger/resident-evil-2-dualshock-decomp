/* identical to func_800402F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 D_800CFD04;
extern u16 gPlayerLife;
extern s16 D_800CFD12;

void func_80040310(s32 arg0) {
    u16 temp_v0;

    temp_v0 = gPlayerLife + arg0;
    gPlayerLife = temp_v0;
    D_800CFD04 &= 0xEFFF;
    if ((s16) temp_v0 > D_800CFD12) {
        gPlayerLife = (u16) D_800CFD12;
    }
}


