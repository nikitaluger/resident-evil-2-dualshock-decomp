/* identical to func_8008B014 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008835C(void);
void func_80086100(s32, s32);
extern s32 D_800AD1F4;
extern s32 D_800ACDA8;
extern s32 D_800ACDAC;

void func_8008AFCC(void) {
    D_800AD1F4 = 0;
    func_8008835C();
    D_800ACDA8 = 0;
    D_800ACDAC = 0;
    func_80086100(0, 0);
}
