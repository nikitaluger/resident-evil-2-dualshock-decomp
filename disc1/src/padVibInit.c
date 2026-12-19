/* identical to func_800396B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
/* Partial candidate from function #17179869603 in project #4; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 *D_800A268C;
extern s32 *D_800A2690;
extern s8 D_800CBC20;
extern s8 D_800CBC21;
extern char D_800EAAD8[];
extern char D_800EAC28[];

void padVibInit(void) {
    s32 var_v1;
    u32 var_a0;

    var_a0 = 0;
    var_v1 = 0;
    do {
        *(D_800EAAD8 + var_v1) = 0;
        *(D_800EAC28 + var_v1) = 0;
        var_a0 += 1;
        var_v1 += 0xA;
    } while (var_a0 < 0x21U);
    D_800A268C = D_800EAAD8;
    D_800A2690 = D_800EAC28;
    D_800CBC21 = 0;
    D_800CBC20 = 0;
}
