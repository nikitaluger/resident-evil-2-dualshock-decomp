/* identical to func_8005A888 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_8007CCB8(s16); /* matched callee */
extern s32 D_800CFB2C;
extern s8 D_800D7578;
extern u8 D_800D7579;
extern s8 D_800D757A;
extern s8 D_800D7580;
extern u8 D_800D7581;
extern s8 D_800D7582;
extern s8 D_800D7588;
extern u8 D_800D7589;
extern s8 D_800D758A;

void func_8005A860(void) {
    if (!(D_800CFB2C & 0x2000)) {
        if ((D_800D7579 != 0xFF) && (D_800D7579 == 0) && (D_800D757A >= 0)) {
            func_8007CCB8((s16) D_800D757A);
            D_800D7578 = 1;
        }
        if ((D_800D7581 != 0xFF) && (D_800D7581 == 0) && (D_800D7582 >= 0)) {
            func_8007CCB8((s16) D_800D7582);
            D_800D7580 = 1;
        }
        if ((D_800D7589 != 0xFF) && (D_800D7589 == 0) && (D_800D758A >= 0)) {
            func_8007CCB8((s16) D_800D758A);
            D_800D7588 = 1;
        }
    }
}
