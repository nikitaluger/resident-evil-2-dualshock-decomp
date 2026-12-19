/* identical to func_8006FBD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CE2BC;
extern s32 D_800CE2C8;
extern u8 D_800D5BA9[];
extern s8 D_800D5BB4;
void func_8005BA00();

void func_8006FB8C(void) {
    if ((D_800CE2BC & 0x4000) != 0) {
        u8 *pRtn;

        pRtn = &D_800D5BA9[0];
        D_800D5BB4 = 1;
        (*pRtn)++;
        func_8005BA00(0x04040000, 0);
    } else {
        if ((D_800CE2C8 & 0x3000) != 0) {
            func_8005BA00(0x04060000, 0);
            D_800D5BA9[0] = 0;
        }
    }
}
