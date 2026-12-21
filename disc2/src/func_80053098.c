/* identical to func_800530C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSceAotTable;
extern s8 gSceRegisteredPartCount;

void func_80053098(void) {
    char *var_v1;
    s32 var_v0;

    var_v1 = &gSceAotTable;
    var_v0 = 0x20;
    do {
        *(s32 *)var_v1 = 0;
        var_v0 -= 1;
        var_v1 += 4;
    } while (var_v0 != 0);
    gSceRegisteredPartCount = 0;
}
