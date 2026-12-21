/* identical to func_80079728 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_spuDmaDirect;
extern s32 D_800AB244;

void spuSetTransferMode(s32 arg0) {
    s32 var_v0;

    switch (arg0) {
    case 0:
        var_v0 = 0;
        break;
    case 1:
        var_v0 = 1;
        break;
    default:
        var_v0 = 0;
        break;
    }
    D_800AB244 = arg0;
    g_spuDmaDirect = var_v0;
}
