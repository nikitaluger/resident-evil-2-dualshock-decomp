/* identical to func_8008B1DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80087EB8();
void func_8008835C();
void func_8008BCF8();

extern u8 D_800AD1F8[];
extern u8 *D_800AD200;
extern s32 D_800AD21C;
extern u8 D_800AD220;
extern u8 D_800AD22B;

s32 func_8008B194(u8 arg0, u8 *arg1) {
    u8 *p;
    u8 *q;

    func_8008835C();
    p = D_800AD1F8;
    *p = arg0;
    if (arg1 != 0) {
        q = p + 1;
        func_8008BCF8(q, arg1);
        D_800AD200 = q;
    } else {
        D_800AD200 = 0;
    }
    D_800AD21C = 1;
    if (D_800AD1F8[0] == 7) goto case7;
    if (D_800AD1F8[0] == 8) goto case8;
    goto skip;

case7:
    if (D_800AD22B != 1) goto skip;
    goto reset;
case8:
    if (D_800AD22B == 1) goto skip;
reset:
    D_800AD1F8[0] = 1;
    D_800AD200 = 0;
skip:
    if (func_80087EB8(D_800AD1F8[0], D_800AD200, 0, 1) != 0) {
        D_800AD21C = 0;
        return 0;
    }
    D_800AD220 = D_800AD1F8[0];
    return 1;
}
