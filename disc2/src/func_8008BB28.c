/* identical to func_8008BB70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD1F4;
extern u8 D_800AD1F8;
extern s32 D_800AD210;
extern s32 D_800AD214;
extern s32 D_800AD23C[];
extern s32 (*volatile D_800C3EC8)(s32 arg0, u8 *arg1);
void func_8008BBF4(u8 *arg0);

void func_8008BB28(s32 arg0, u8 *arg1) {
    u8 *var_s0;
    s32 va0;

    var_s0 = arg1;
    va0 = arg0;
    if ((D_800AD23C[D_800AD1F8] != 0) || ((va0 & 0xFF) == 5)) {
        func_8008BBF4(var_s0);
    }
    if (*var_s0 & 0x10) {
        D_800AD210 = 2;
        D_800AD214 = 0xC;
    }
    if ((D_800C3EC8 != NULL) && (D_800AD1F4 != 0)) {
        D_800C3EC8(va0 & 0xFF, var_s0);
    }
}
