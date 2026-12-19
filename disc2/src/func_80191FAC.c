/* identical to func_80191F94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_80197018[];
extern u8 D_80197019;
extern u8 D_8019701A;
extern s16 D_8019702E;
extern s16 D_80197030;
extern s32 D_80197034;
void func_8002BDA8(s32, s32);
void func_80195958(void);

void func_80191FAC(void) {
    u8 *p;

    p = D_80197018;
    switch (D_8019701A) {
    case 0:
        func_8002BDA8(0, 0);
        D_8019702E = 0x36;
        D_80197034 = 0x16;
        D_80197030 = 0;
        D_8019701A = 1;
    case 1:
        p[1] = 1;
        p[2] = 0;
        break;
    case 2:
        D_80197019 = 1;
        D_8019701A = 0;
        break;
    }
    func_80195958();
}
