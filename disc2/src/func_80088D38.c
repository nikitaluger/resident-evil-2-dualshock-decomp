/* identical to func_80088D80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800EA1EC;
extern s32 D_800EAD34;
extern s32 D_800EAD54;
extern s32 D_800EAE54;

s32 func_80088D38(s32 *arg0, u16 **arg1) {
    volatile u16 *var_a2;

    var_a2 = D_800EAD54 + (D_800EA1EC << 5);
    if (*var_a2 == 1) {
        D_800EA1EC = 0;
        if (D_800EAD34 != 0) {
            *var_a2 = 0;
        }
        var_a2 = D_800EAD54 + (D_800EA1EC << 5);
    }
    if (*var_a2 == 2) {
        *var_a2 = 4;
        *arg0 = D_800EAD54 + (D_800EAE54 << 5) + (D_800EA1EC * 0x7E0);
        *arg1 = (u16 *)var_a2;
        return 0;
    }
    return 1;
}
