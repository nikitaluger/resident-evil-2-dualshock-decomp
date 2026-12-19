/* identical to func_8008EBF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008EDA4(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, s32 *arg6, s32 *arg7, s32 *arg8);
s32 func_8008ED84(void *arg0, void *arg1, void *arg2);
s32 func_8008EE3C(s32 arg0, void *arg1, s32 arg2, void *arg3);
typedef struct { s32 field_0; s32 field_4; } __attribute__((packed)) Pair32;
typedef struct { s32 field_0; } __attribute__((packed)) Single32;
typedef struct {
    u8 pad_0[0xC];
    u16 field_C;
    u16 field_E;
    Single32 field_10;
    s32 field_14;
    Pair32 field_18;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    Pair32 field_30;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    Pair32 field_48;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 pad_64[0x44];
    Pair32 *field_A8;
    Pair32 *field_AC;
    Pair32 *field_B0;
} BaseStruct;
s32 func_8008EBAC(Pair32 *arg0, Pair32 *arg1, Pair32 *arg2, void *arg3, void *arg4, s32 *arg5, void *arg6, s32 *arg7, s32 *arg8, s32 arg9, s32 arg10, BaseStruct *arg11) {
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    void *temp_60;
    s32 var_s1;
    var_s1 = arg9;
    arg11->field_A8 = &arg11->field_18;
    arg11->field_AC = &arg11->field_30;
    arg11->field_B0 = &arg11->field_48;
    arg11->field_18 = *arg0;
    arg11->field_30 = *arg1;
    arg11->field_48 = *arg2;
    temp_60 = &arg11->field_60;
    if (func_8008EDA4(&arg11->field_18, &arg11->field_30, &arg11->field_48, &arg11->field_28, &arg11->field_40, &arg11->field_58, &sp28, &sp2C, &sp30) > 0) {
        func_8008ED84(&arg11->field_2C, &arg11->field_44, &arg11->field_5C);
        arg11->field_14 = arg10;
        arg11->field_10 = *(Single32 *)arg6;
        arg11->field_C = *(u16 *)((u8 *)arg3 + 2);
        arg11->field_E = *(u16 *)((u8 *)arg4 + 2);
        arg11->field_20 = *(s32 *)arg3;
        arg11->field_38 = *(s32 *)arg4;
        arg11->field_50 = *arg5;
        arg11->field_24 = *(s32 *)arg6;
        arg11->field_3C = *arg7;
        arg11->field_54 = *arg8;
        var_s1 = func_8008EE3C(var_s1, arg11, 0, temp_60);
    }
    return var_s1;
}
