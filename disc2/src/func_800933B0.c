/* identical to func_800933F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80090250(void);
s32 func_8009884C();
extern s32 D_800126E8;
extern s32 D_800126FC;
extern s32 D_80012724;
extern s32 D_8001273C;
extern s32 D_80012754;
s32 func_800933B0(void *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    s32 temp_s2;
    s32 var_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    temp_s2 = arg0 + 0xC;
    if (func_80090250() == 2) {
        func_8009884C(&D_800126E8);
    }
    if (func_80090250() == 2) {
        func_8009884C(&D_800126FC, *(s32 *)((s8 *)arg0 + 0), *(s32 *)((s8 *)arg0 + 4), *(s32 *)((s8 *)arg0 + 8), arg1);
    }
    if (func_80090250() == 2) {
        temp_v0 = (arg1 * 0x1C) + temp_s2;
        func_8009884C(&D_80012724, *(s32 *)((s8 *)temp_v0 + 0), *(s32 *)((s8 *)temp_v0 + 4));
    }
    if (func_80090250() == 2) {
        temp_v0_2 = (arg1 * 0x1C) + temp_s2;
        func_8009884C(&D_8001273C, *(s32 *)((s8 *)temp_v0_2 + 8), *(s32 *)((s8 *)temp_v0_2 + 0xC));
    }
    if (func_80090250() == 2) {
        temp_v0_3 = (arg1 * 0x1C) + temp_s2;
        func_8009884C(&D_80012754, *(s32 *)((s8 *)temp_v0_3 + 0x10), *(s32 *)((s8 *)temp_v0_3 + 0x14));
    }
    temp_v1 = ((arg1 * 8 - arg1) * 4) + temp_s2;
    *arg3 = temp_s2 + *(s32 *)((s8 *)temp_v1 + 0);
    *arg4 = temp_s2 + *(s32 *)((s8 *)temp_v1 + 8);
    *arg2 = temp_s2 + *(s32 *)((s8 *)temp_v1 + 0x10);
    return *(s32 *)((s8 *)temp_v1 + 0x14);
}
