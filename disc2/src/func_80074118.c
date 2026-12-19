/* identical to func_80074160 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008F8D0();
extern char D_800AAFE0[];
extern char D_800AAFE2[];
extern s16 D_800AAFEA;
extern s16 D_800AAFEE;
extern u8 D_800CE598[];
extern s16 D_800D5BF4;
extern s16 D_800D5BF6;
extern char D_800D6A10[];

void func_80074118(s32 arg0) {
    s32 sp10;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_fp;
    s32 var_s0;
    void *temp_a1;
    void *temp_s7;
    void *var_s1;
    void *var_s2;
    s32 var_s3;
    void *var_s4;

    sp10 = arg0;
    var_s4 = (void *)0x80198C00;
    var_s2 = (void *)0x80198C80;
    var_s3 = 6;
    temp_s5 = D_800D5BF4;
    temp_s6 = D_800D5BF6;
    temp_s7 = &D_800CE598[(D_800CE598[0] << 5) - 0x23E0];
    if (arg0 != 0) {
        var_s3 = 0x11;
        var_fp = 0x93;
        D_800AAFEE = 0x91;
        D_800AAFEA = 0x91;
    } else {
        var_fp = 0x5A;
        D_800AAFEE = 0x55;
        D_800AAFEA = 0x55;
    }
    if (D_800CE598[0] != 0) {
        var_s4 += 0x18;
        var_s2 += 0x14;
    }
    var_s1 = var_s2 + 0xA;
    var_s0 = var_s3 * 4;
    do {
        var_s0 -= 4;
        var_s3 -= 1;
        temp_a1 = var_s2;
        *(s16 *)((s8 *)var_s1 - 2) = (s16) (*(u16 *)(D_800AAFE0 + var_s0) + temp_s5);
        *(s16 *)((s8 *)var_s1) = (s16) (*(u16 *)(D_800AAFE2 + var_s0) + temp_s6);
        func_8008F8D0(temp_s7, temp_a1);
        var_s2 += 0x28;
        var_s1 += 0x28;
    } while (var_s3 != 0);
    temp_v1 = temp_s5 + 0xD2;
    temp_v0 = temp_s6 + var_fp;
    *(s16 *)((s8 *)var_s4 + 8) = temp_s5;
    *(s16 *)((s8 *)var_s4 + 0xA) = temp_s6;
    *(s16 *)((s8 *)var_s4 + 0xC) = temp_v1;
    *(s16 *)((s8 *)var_s4 + 0xE) = temp_s6;
    *(s16 *)((s8 *)var_s4 + 0x10) = temp_s5;
    *(s16 *)((s8 *)var_s4 + 0x12) = temp_v0;
    *(s16 *)((s8 *)var_s4 + 0x14) = temp_v1;
    *(s16 *)((s8 *)var_s4 + 0x16) = temp_v0;
    if (sp10 == 0) {
        func_8008F8D0(temp_s7, var_s4);
    }
    func_8008F8D0(temp_s7, (D_800CE598[0] * 0xC) + D_800D6A10);
}
