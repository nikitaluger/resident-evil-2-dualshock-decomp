/* identical to func_8005A338 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_800D4C02[];
extern void *D_800CE2DC;
extern s32 D_800DBB44;
extern s32 D_800DBB38;
extern s32 D_800D7560;

s16 func_80085350(s32, s16, s32);
s32 func_80084E78(s8);
s8 func_80085280(s8);

void func_8005A310(void) {
    s32 temp_v1;
    s8 temp_v0;
    s8 temp_v0_2;

    if (D_800D4C02[0] != -1) {
        func_80084E78(D_800D4C02[0]);
        D_800D4C02[0] = -1;
    }
    /*__repair_chain_scope*/do { temp_v1 = ((s32 *)D_800CE2DC)[2];
    D_800DBB44 = temp_v1; } while (0);
    /*__repair_chain_scope*/do { D_800DBB38 = temp_v1; } while (0);
    D_800D7560 = ((s32 *)D_800CE2DC)[3];
    do {
        temp_v0 = func_80085350(D_800D7560, 2, 0x14440);
        D_800D4C02[0] = temp_v0;
    } while (temp_v0 == -1);
    do {
        temp_v0_2 = func_80085280(D_800D4C02[0]);
        D_800D4C02[0] = temp_v0_2;
    } while (temp_v0_2 == -1);
}
