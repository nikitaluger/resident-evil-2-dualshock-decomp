/* identical to func_8008AF04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008BEF4();
extern s32 D_800AD1F4[];
extern s8 D_800AD1F8;
extern s32 D_800AD200[];
extern s32 D_800AD20C[5];
extern s8 D_800AD220;
extern s8 D_800AD221;
extern s8 D_800AD226;
extern s8 D_800AD227;
extern s8 D_800AD228;
extern s8 D_800AD229;
extern s8 D_800AD22A;
extern s8 D_800AD22B;
extern s32 D_800AD22C;
extern s32 D_800AD230;
extern s32 D_800AD234;
extern s32 D_800AD238;

void func_8008AEBC(void) {
    u8 *var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u8 *var_v0;

    D_800AD1F4[0] = 0;
    var_v1 = 3;
    var_a0 = (u8 *)&D_800AD1F4[0] + 8;
    D_800AD1F8 = 0;
    do {
        *var_a0 = 0;
        var_v1 -= 1;
        var_a0 -= 1;
    } while (var_v1 >= 0);
    D_800AD200[0] = 0;
    var_v1 = 7;
    var_v0 = (u8 *)&D_800AD200[0] + 0xB;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    } while (var_v1 >= 0);
    D_800AD20C[0] = 0;
    D_800AD20C[1] = 2;
    D_800AD20C[2] = 0xE;
    D_800AD20C[3] = 0x15;
    D_800AD20C[4] = 0;
    D_800AD220 = 0;
    D_800AD221 = 0;
    func_8008BEF4(0, (u8 *)&D_800AD20C[0] + 0x16);
    D_800AD226 = 0;
    D_800AD227 = 0;
    D_800AD228 = 0;
    D_800AD229 = 0;
    D_800AD22A = 0;
    D_800AD22B = 0;
    D_800AD22C = 0;
    D_800AD230 = 1;
    D_800AD234 = 0;
    D_800AD238 = 0;
}
