/* identical to func_80059654 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 D_800D4C00;
extern s8 D_800D4C01;
extern s8 D_800D4C02;
extern s8 D_800D4C03;
extern s8 D_800D4C04;
extern s8 D_800D4C05;
extern s8 D_800D4C06;
extern s32 D_800D4C30;
extern s16 D_800D4C88;
extern char D_800D4ED0[];
extern s32 D_800D7614;
extern s16 D_800D77F4;
extern s32 D_800D8C9C;
extern s8 D_800DBB28;
extern s32 D_800DBB30;
extern s32 D_800DBB34;
extern s32 D_800DBB38;
extern s32 D_800DBB3C;
extern s32 D_800DBB44;
extern s32 D_800DCB54;
extern s8 D_800DFA97;
extern s32 D_800E2A3C;

void func_8005962C(void) {
    s32 k0, k1;
    char *p;
    char *var_a1;
    char *var_a2;
    char *var_a3;
    char *var_t0;
    char *var_t1;
    char *var_t2;
    char *var_t3;
    char *var_t4;
    char *var_t5;
    s32 var_t6;

    k0 = 0x7F007F;
    k1 = 0x400040;
    var_t6 = 0x18;
    p = D_800D4ED0;
    var_t5 = p + 0x31C;
    var_t4 = p + 0x318;
    var_t3 = p + 0x314;
    var_t2 = p + 0x310;
    var_t1 = p + 0x30C;
    var_t0 = p + 0x308;
    var_a3 = p + 0x304;
    var_a2 = p + 0x300;
    var_a1 = &D_800D4C88;
    {
    D_800DBB28 = 0;
    D_800DFA97 = 0;
    D_800D77F4 = 0;
    D_800E2A3C = 0;
    D_800DCB54 = k0;
    D_800D7614 = k1;
    }
    D_800D8C9C = k1;
    D_800D4C30 = k0;
    D_800D4C03 = -1;
    D_800D4C02 = -1;
    D_800D4C01 = -1;
    D_800D4C00 = -1;
    D_800D4C06 = -1;
    D_800D4C05 = -1;
    D_800D4C04 = -1;
    do {
        var_t5 -= 0x20;
        var_t4 -= 0x20;
        var_t3 -= 0x20;
        var_t2 -= 0x20;
        var_t1 -= 0x20;
        var_t0 -= 0x20;
        var_a3 -= 0x20;
        var_a2 -= 0x20;
        var_a1 -= 2;
        var_t6 -= 1;
        *(s16 *)var_a1 = 0;
        *(s32 *)var_a2 = 0;
        *(s32 *)var_a3 = 0;
        *(s32 *)var_t0 = 0;
        *(s32 *)var_t1 = 0;
        *(s32 *)var_t2 = 0;
        *(s32 *)var_t3 = 0;
        *(s32 *)var_t4 = 0;
        *(s32 *)var_t5 = 0;
    } while (var_t6 != 0);
    D_800DBB30 = 0x801FB700;
    D_800DBB34 = 0x801FAA00;
    D_800DBB44 = 0;
    D_800DBB3C = 0;
    D_800DBB38 = 0;
}
