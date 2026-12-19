/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 D_800CFD4C;
extern u16 D_800CFD4E;
extern s16 D_800CFD5A;

void func_800402F4(s32 arg0) {
    u16 temp_v0;

    temp_v0 = D_800CFD4E + arg0;
    D_800CFD4E = temp_v0;
    D_800CFD4C &= 0xEFFF;
    if ((s16) temp_v0 > D_800CFD5A) {
        D_800CFD4E = (u16) D_800CFD5A;
    }
}


