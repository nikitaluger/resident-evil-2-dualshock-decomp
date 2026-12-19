/* identical to func_80088578 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800ACDA8;
extern s32 D_800ACDAC;
extern s32 D_800ACDB8;
extern s32 D_800ACDBC;

void func_8008603C(void);
void func_8008606C();
void func_80088AD8(void);

void func_80088530(void) {
    D_800ACDAC = 0;
    D_800ACDA8 = 0;
    D_800ACDBC = 0;
    D_800ACDB8 = 0;
    func_8008603C();
    func_8008606C(2, func_80088AD8);
}
