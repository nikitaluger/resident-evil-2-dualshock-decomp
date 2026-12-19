/* identical to func_8003324C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800D7590[];
extern s32 D_800D5220;
extern s32 D_800D7630;
extern u16 D_800D75DE;
extern u16 D_800D75E2;
extern u16 D_800D75E4;
extern u16 D_800D75E6;
extern u16 D_800D75E8;
extern s8 D_800D763C;

void func_80088E1C(void);
void func_8009061C(u16 *arg0, s32 arg1);
void func_80094A10(s32 arg0, u16 arg1);

void func_80033268(void) {
    u16 temp_v0;
    u16 *p;

    p = D_800D7590;
    if (D_800D5220 != 0) {
        func_80088E1C();
        D_800D5220 = 0;
    }
    p[0] = D_800D75DE;
    func_8009061C(p, D_800D7630);
    temp_v0 = D_800D75E6 + 1;
    D_800D75E6 = temp_v0;
    if (temp_v0 < D_800D75E8) {
        D_800D75DE += D_800D75E2;
        func_80094A10(D_800D7630, D_800D75E4);
        return;
    }
    D_800D763C = 1;
}
