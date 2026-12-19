/* identical to func_8002B6D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8002C968();
void func_80059410();
void func_8007697C();
void func_8008F984();
void func_8008FAEC();
void func_80094828();
s32 func_80012FB8();
s32 func_8002BDA8();
s32 func_80031F1C();
s32 func_80031F88();
s32 func_80031FB0();
s32 func_80059964();
s32 func_800769F8();
s32 func_8008D224();
s32 func_800902BC();
s32 func_80096054();
extern char D_80010A08[];
extern char D_8009DB68[];
extern char D_8009DBA8[];
extern s32 D_800CE2D0;
extern s8 D_800CE599;
extern s32 D_800CFB2C;
extern s8 D_800CFB3D;
extern s16 D_800CFBA8;
extern char D_800DFA98[];
extern u8 D_800DFD11[];
extern s32 func_8002CAE0;

void func_8002B6D4(void) {
char * __repair_loop_constant;

    char *sp10;
    char *var_fp;
    char *var_s1;
    char *var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_v1;
    char *var_s4_2;
    s32 var_s3_2;

    func_80059410();
    __repair_loop_constant = D_800DFA98;
var_s5 = 0;
    func_8008D224();
    func_8007697C(0, 0, 0x400, 0x200);
    func_800902BC(1);
    func_8002BDA8(2, 0);
    var_fp = D_800DFA98;
    var_s7 = 0x13C;
    var_s6 = 0;
    do {
        var_s2_2 = 0;
        sp10 = __repair_loop_constant + var_s7;
        var_s1 = var_fp;
        var_s4 = 0xC;
        var_s3 = var_s6;
loop_2:
        temp_s0 = sp10 + var_s4;
        temp_v1 = __repair_loop_constant + var_s3;
        *(s16 *)((s8 *)temp_v1 + 0x150) = 0;
        *(s16 *)((s8 *)temp_v1 + 0x154) = 0x140;
        *(s16 *)((s8 *)temp_v1 + 0x152) = 0;
        *(s16 *)((s8 *)temp_v1 + 0x156) = 0xF0;
        func_8008FAEC(temp_s0);
        func_8008F984(temp_s0, 1);
        *(s8 *)((s8 *)var_s1 + 0x14C) = 0;
        *(s8 *)((s8 *)var_s1 + 0x14D) = 0;
        *(s8 *)((s8 *)var_s1 + 0x14E) = 0;
        var_s1 += 0x10;
        var_s4 += 0x10;
        var_s2_2 += 1;
        var_s3 += 0x10;
        var_s2 = (var_s2_2 < 2);
        if (var_s2) {
            goto loop_2;
        }
        var_fp += 0x4C;
        var_s7 += 0x4C;
        var_s5 += 1;
        var_s6 += 0x4C;
    } while (var_s5 < 4);
    func_80031FB0(1);
    D_800DFD11[0] = 0;
    func_80031F88(1, &func_8002CAE0);
    if (D_800DFD11[0] == 0) {
        do {
            func_80031FB0(1);
        } while (D_800DFD11[0] == 0);
    }
    var_s5 = 0;
    func_8002C968();
    func_80094828(0);
    var_s4_2 = D_8009DB68;
    do {
        var_s2_2 = 0;
        var_s3_2 = var_s5 << 5;
        var_s1_2 = var_s4_2;
loop_8:
        temp_s0_2 = (void *)var_s3_2;
        temp_s0_2 += (s32)var_s1_2;
        func_8008FAEC(temp_s0_2);
        func_8008F984(temp_s0_2, 1);
        var_s2_2 += 1;
        var_s1_2 += 0x10;
        if (var_s2_2 < 2) {
            goto loop_8;
        }
        temp_s0_2 = (void *)(var_s5 << 4);
        var_s2 = (s32)D_8009DBA8;
        temp_s0_2 += var_s2;
        func_8008FAEC(temp_s0_2);
        func_8008F984(temp_s0_2, 1);
        var_s5 += 1;
    } while (var_s5 < 2);
    func_80012FB8(0xE1, 0x8011A000, 1, D_80010A08);
    D_800CFBA8 = 0x1C;
    func_800769F8(0x8011A000);
    D_800CFB3D = 0;
    D_800CE599 = 0;
    func_80059964(0);
    func_80096054(0, 1, 2);
    D_800CE2D0 = 0xD2706CA4;
    D_800CFB2C |= 2;
    func_80031F1C(0);
}
