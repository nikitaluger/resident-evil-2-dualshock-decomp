/* identical to func_8008C74C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800D4C24;
void func_8008997C(void);
void func_8008C7E4(void);
void *func_8008CC58(void *arg0);
void *func_8008CC44(void *arg0);
s32 func_8008A560(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_8008C704(s32 arg0, s32 arg1) {
    s32 var_v0;
    void *temp_s1;
    void *temp_s0;

    if (arg1 & 0x100) {
        if (arg1 & 0x20) {
            D_800D4C24 = 0;
        } else {
            D_800D4C24 = 1;
        }
        temp_s1 = func_8008CC58((void *)func_8008997C);
        temp_s0 = func_8008CC44((void *)func_8008C7E4);
        var_v0 = func_8008A560(arg1 & 0xFF, arg0, 0x1B, 0, -1);
        if (var_v0 == 0) {
            func_8008CC58(temp_s1);
            func_8008CC44(temp_s0);
            return 0;
        }
        return var_v0;
    }
    return func_8008A560(arg1 & 0xFF, arg0, 0x1B, 0, -1);
}
