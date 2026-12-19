extern s32 D_800EA234;
extern s32 D_800EAD7C;
extern s32 D_800EAD9C;
extern s32 D_800EAE9C;

s32 func_80088D80(s32 *arg0, u16 **arg1) {
    volatile u16 *var_a2;

    var_a2 = D_800EAD9C + (D_800EA234 << 5);
    if (*var_a2 == 1) {
        D_800EA234 = 0;
        if (D_800EAD7C != 0) {
            *var_a2 = 0;
        }
        var_a2 = D_800EAD9C + (D_800EA234 << 5);
    }
    if (*var_a2 == 2) {
        *var_a2 = 4;
        *arg0 = D_800EAD9C + (D_800EAE9C << 5) + (D_800EA234 * 0x7E0);
        *arg1 = (u16 *)var_a2;
        return 0;
    }
    return 1;
}
