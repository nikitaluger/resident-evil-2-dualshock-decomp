extern s32 D_800AB250;
extern s32 D_800AB280;
extern s32 D_800AB288;
s32 func_80095714(s32 arg0);

s32 func_80085DF8(s32 arg0) {
  s32 sentinel_const0 = 1;
    s32 var_v0;

    if ((D_800AB288 == sentinel_const0) || (D_800AB250 == sentinel_const0)) {
        return 1;
    }
    var_v0 = func_80095714(D_800AB280);
    if (arg0 == sentinel_const0) {
        while (var_v0 == 0) {
            var_v0 = func_80095714(D_800AB280);
        }
        var_v0 = 1;
        goto block_8;
    }
    if (var_v0 == sentinel_const0) {
block_8:
        D_800AB250 = var_v0;
    }
    return var_v0;
}
