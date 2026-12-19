/* identical to func_800598A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800D7578[];
extern u8 D_800D780E;
extern u8 D_800D780F;
extern s32 D_800EAD9C;
extern s32 D_800EADF8;

void func_80059880(void) {
    s32 k;

    D_800EADF8 = 0;
    D_800EAD9C = 0;
    D_800D780F = 0xFF;
    D_800D780E = 0xFF;
    k = 3;
    do {
        k--;
        *(s32 *)(D_800D7578 + (k * 8)) = -0x100;
        *(s32 *)(D_800D7578 + (k * 8) + 4) = 0x6E006E;
    } while (k != 0);
}
