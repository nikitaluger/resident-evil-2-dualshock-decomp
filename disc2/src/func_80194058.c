/* identical to func_80194040 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 func_8008F7A4();
void func_8008F984();
void func_8008FA9C();
s32 func_80091264();
extern s32 D_800CFB2C;
extern char D_80196AF4[];
extern char D_80196AF6[];
extern char D_80196AF8[];
extern char D_80196AFA[];
extern char D_80196AFC[];
extern char D_80196AFD[];
extern char D_80196AFE[];
extern char D_80196AFF[];
extern char D_80196B00[];
extern char D_80196B01[];
extern void *D_80197050;

void func_80194058(void) {
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    u32 var_s3;
    u32 var_s6;
    s32 var_fp;
    s32 var_s7;
    s32 temp_ret;
    void *temp_s0;
    void *temp_s1;

    var_s6 = 0;
    var_s5 = 0x28;
    var_s4 = 0;
    do {
        var_s3 = 0;
        var_fp = var_s4;
        var_s7 = var_s5;
        var_s2 = 0;
loop_2:
        temp_s1 = D_80197050 + (var_s3 << 6);
        temp_s0 = temp_s1 + var_fp;
        M2C_FIELD(temp_s0, s32 *, 4) = 0x808080;
        M2C_FIELD(temp_s0, u16 *, 8) = (u16) *(u16 *)(D_80196AF4 + var_s2);
        M2C_FIELD(temp_s0, u16 *, 0xA) = (u16) *(u16 *)(D_80196AF6 + var_s2);
        M2C_FIELD(temp_s0, u16 *, 0x10) = (u16) *(u16 *)(D_80196AF8 + var_s2);
        M2C_FIELD(temp_s0, u16 *, 0x12) = (u16) *(u16 *)(D_80196AFA + var_s2);
        var_s3 += 1;
        M2C_FIELD(temp_s0, u8 *, 0xC) = (u8) *(D_80196AFC + var_s2);
        M2C_FIELD(temp_s0, u8 *, 0xD) = (u8) *(D_80196AFD + var_s2);
        M2C_FIELD(temp_s0, s16 *, 0xE) = (s16) ((*(D_80196AFF + var_s2) + 0x1E0) << 6);
        func_8008FA9C(temp_s0);
        temp_s1 = temp_s1 + var_s7;
        func_8008F984(temp_s0, (s32) *(D_80196B00 + var_s2));
        temp_ret = func_8008F7A4(1, (s32) *(D_80196B01 + var_s2), (*(D_80196AFE + var_s2)) << 6, 0);
        var_s2 += 0xE;
        func_80091264(temp_s1, 0, 0, temp_ret & 0xFFFF, 0);
        if (var_s3 < 0x3EU) {
            goto loop_2;
        }
        var_s5 += 0xC;
        var_s6 += 1;
        var_s4 += 0x14;
    } while (var_s6 < 2U);
    if (D_800CFB2C & 1) {
        M2C_FIELD(D_80197050, u16 *, 0x888) += 0x10;
        M2C_FIELD(D_80197050, u16 *, 0x88A) -= 4;
        M2C_FIELD(D_80197050, u16 *, 0x89C) += 0x10;
        M2C_FIELD(D_80197050, u16 *, 0x89E) -= 4;
    }
}
