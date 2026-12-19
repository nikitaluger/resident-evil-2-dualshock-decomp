/* identical to func_8008A254 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80089A6C();
void func_8008BCD4();
void func_8008BC74();
extern s32 D_800C3D40;
extern s8 D_800C3D44;
extern char D_800C3D45[];
extern s32 D_800C3D50;
extern s8 D_800C3D54;
extern char D_800C3D55[];
extern s32 D_800C3D60;
extern s8 D_800C3D64;
extern char D_800C3D65[];
extern u8 D_800C3D70[];
extern s32 D_800C3E30;
extern s32 D_800C3E34;
extern s32 D_800C3E38;
extern char D_800C3E3C[];
extern s32 D_800C3EBC;
extern s32 D_800DCC60;
extern s32 D_800DCC64;

s32 func_8008A20C(void) {
    u8 *var_s0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v1;

    func_8008BC74();
    var_v1 = 0;
    D_800DCC60 = 0;
    D_800DCC64 = 0;
    D_800C3D60 = 0;
    D_800C3D50 = 0;
    D_800C3D40 = 0;
    D_800C3D64 = 0;
    D_800C3D54 = 0;
    D_800C3D44 = 0;
    do {
        *(D_800C3D45 + var_v1) = 0;
        *(D_800C3D55 + var_v1) = 0;
        *(D_800C3D65 + var_v1) = 0;
        var_v1 += 1;
    } while (var_v1 < 8);
    var_s1 = 0;
    var_s0 = D_800C3D70;
    do {
        func_80089A6C(var_s0);
        var_s1 += 1;
        var_s0 += 0x18;
    } while (var_s1 < 8);
    var_v0 = 0x70;
    D_800C3E34 = 0;
    D_800C3E30 = 0;
    D_800C3E38 = 0;
    do {
        *(s32 *)(D_800C3E3C + var_v0) = 0;
        var_v0 -= 0x10;
    } while (var_v0 >= 0);
    D_800C3EBC = 0;
    func_8008BCD4();
    return 1;
}
