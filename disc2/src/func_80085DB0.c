/* identical to func_80085DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AB20C;
extern s32 D_800AB23C;
extern s32 D_800AB244;
s32 func_800956CC(s32 arg0);

s32 func_80085DB0(s32 arg0) {
  s32 sentinel_const0 = 1;
    s32 var_v0;

    if ((D_800AB244 == sentinel_const0) || (D_800AB20C == sentinel_const0)) {
        return 1;
    }
    var_v0 = func_800956CC(D_800AB23C);
    if (arg0 == sentinel_const0) {
        while (var_v0 == 0) {
            var_v0 = func_800956CC(D_800AB23C);
        }
        var_v0 = 1;
        goto block_8;
    }
    if (var_v0 == sentinel_const0) {
block_8:
        D_800AB20C = var_v0;
    }
    return var_v0;
}
