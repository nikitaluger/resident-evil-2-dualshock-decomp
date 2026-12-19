/* identical to func_8005CE30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8007A474(s16 arg0, s16 arg1);
void func_8007CABC(s16 arg0);
void func_8007CCB8(s16 arg0);
void func_8007EFD0(s16 arg0, s16 arg1, s16 arg2);
extern u8 D_800D7578[];
extern u8 D_800D757C[];
extern u8 D_800EADF4;

void func_8005CE08(s32 arg0) {
    s16 temp_a1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    char *var_s1;
    char *var_s0;
    char *base;

    var_s4 = 5;
    var_s3 = 1;
    base = (char *)D_800D7578;
    var_s1 = base + 0x18;
    var_s0 = base + 0x1A;
    var_s2 = 0x18;
    do {
        var_s1 -= 8;
        var_s0 -= 8;
        var_s2 -= 8;
        if (arg0 != 0) {
            if (*(u8 *)var_s1 == var_s4) {
                temp_a1 = (s16)((*(u16 *)(D_800D757C + var_s2) * D_800EADF4) / 100);
                func_8007EFD0((s16) *(s8 *)var_s0, temp_a1, temp_a1);
                func_8007CCB8((s16) *(s8 *)var_s0);
                *(u8 *)var_s1 = (u8)var_s3;
            }
        } else if ((*(u8 *)var_s1 == var_s3) && ((func_8007A474((s16) *(s8 *)var_s0, 0) << 0x10) != 0)) {
            func_8007EFD0((s16) *(s8 *)var_s0, 0, 0);
            func_8007CABC((s16) *(s8 *)var_s0);
            *(u8 *)var_s1 = (u8)var_s4;
        }
    } while (var_s1 != (char *)D_800D7578);
}
