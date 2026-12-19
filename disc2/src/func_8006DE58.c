/* identical to func_8006DEA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008F7E0();
s32 func_8006DAFC();
extern char D_800A9B48[];
extern char D_800A9B49[];
extern char D_800A9B4A[];
extern char D_800A9B4B[];
extern char D_800AA9F4[];
extern char D_800AA9F8[];
extern u8 D_800D5BC2;

#define s8 u8
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} SrcBytes;

void func_8006DE58(void) {
  s32 __repair_entry_var_s1_2;
    s32 temp_v0;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s1;
    s32 cx4;
    u8 temp_fp;
    s32 var_s4_2;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    SrcBytes *var_s1_3;
    void *var_s0_4;
    s32 c4_3;
    s32 c4_1;
    s32 c66_1;
    s32 c80_1;
    s32 cC_1;
    s32 c80_4;
    s32 temp_v1;

    var_s2 = 2;
    c4_1 = 4;
    c66_1 = 0x66;
    c80_1 = 0x80;
    cC_1 = 0xC;
    var_s0 = (void *)0x8019D00E;
    temp_fp = D_800D5BC2;
    do {
        M2C_FIELD(var_s0, s8 *, -0xB) = c4_1;
        M2C_FIELD(var_s0, s8 *, -7) = c66_1;
        M2C_FIELD(var_s0, s8 *, -0xA) = c80_1;
        M2C_FIELD(var_s0, s8 *, -9) = c80_1;
        M2C_FIELD(var_s0, s8 *, -8) = c80_1;
        M2C_FIELD(var_s0, s8 *, -2) = 0;
        M2C_FIELD(var_s0, s8 *, -1) = 0;
        M2C_FIELD(var_s0, s16 *, 2) = cC_1;
        M2C_FIELD(var_s0, s16 *, 4) = cC_1;
        M2C_FIELD(var_s0, s16 *, 0) = func_8008F7E0(0x100, 0x1EC);
        { s32 old, add, sum; do { do { do { do { old = var_s0; } while (0); } while (0); } while (0); } while (0);add = 0x14;sum = old + add;do { do { var_s0 = sum; } while (0); } while (0); }
        var_s2 -= 1;
    } while (var_s2 != 0);
    var_s3 = 0x8019D028;
    var_s4 = 2;
    cx4 = 4;
    do {
        var_s4 -= 1;
        var_s2 = 2;
        var_s0_2 = (void *)(var_s3 + 0xE);
loop_4:
        M2C_FIELD(var_s0_2, s8 *, -0xB) = cx4;
        M2C_FIELD(var_s0_2, s8 *, -7) = 0x66;
        M2C_FIELD(var_s0_2, s8 *, -0xA) = 0x80;
        M2C_FIELD(var_s0_2, s8 *, -9) = 0x80;
        M2C_FIELD(var_s0_2, s8 *, -8) = 0x80;
        M2C_FIELD(var_s0_2, s8 *, -2) = var_s4 * 0xE;
        M2C_FIELD(var_s0_2, s8 *, -1) = 0xC;
        M2C_FIELD(var_s0_2, s16 *, 2) = 0xE;
        M2C_FIELD(var_s0_2, s16 *, 4) = 0xC;
        M2C_FIELD(var_s0_2, s16 *, 0) = func_8008F7E0(0x100, 0x1EC);
        var_s0_2 += 0x14;
        var_s2 -= 1;
        var_s3 += 0x14;
        if (var_s2 != 0) {
            goto loop_4;
        }
    } while (var_s4 != 0);
    c4_3 = 4;
    var_s1_2 = 8;
    do {
        var_s1_2 -= 4;
        var_s2 = 2;
        var_s0_3 = (void *)(var_s3 + 0xE);
__repair_entry_var_s1_2 = var_s1_2;
loop_8:
        M2C_FIELD(var_s0_3, s8 *, -0xB) = c4_3;
        M2C_FIELD(var_s0_3, s8 *, -7) = 0x66;
        M2C_FIELD(var_s0_3, s8 *, -0xA) = 0x80;
        M2C_FIELD(var_s0_3, s8 *, -9) = 0x80;
        M2C_FIELD(var_s0_3, s8 *, -8) = 0x80;
        M2C_FIELD(var_s0_3, u8 *, -2) = (u8) *(D_800A9B48 + __repair_entry_var_s1_2);
        M2C_FIELD(var_s0_3, u8 *, -1) = (u8) *(D_800A9B49 + __repair_entry_var_s1_2);
        M2C_FIELD(var_s0_3, s16 *, 2) = (s16) *(D_800A9B4A + __repair_entry_var_s1_2);
        M2C_FIELD(var_s0_3, s16 *, 4) = (s16) *(D_800A9B4B + __repair_entry_var_s1_2);
        M2C_FIELD(var_s0_3, s16 *, 0) = func_8008F7E0(0x100, 0x1F1);
        var_s3 += 0x14;
        var_s2 -= 1;
        var_s0_3 += 0x14;
        if (var_s2 != 0) {
            goto loop_8;
        }
    } while (var_s1_2 != 0);
    c80_4 = 0x80;
    temp_v0 = temp_fp * 8;
    var_s4_2 = *(D_800AA9F8 + temp_v0);
    temp_v1 = *(s32 *)(D_800AA9F4 + temp_v0);
    do {
        var_s4_2 -= 1;
        var_s1_3 = (SrcBytes *)(temp_v1 + var_s4_2 * 0x10);
        var_s2 = 2;
        var_s0_4 = (void *)(var_s3 + 0xE);
loop_12:
        M2C_FIELD(var_s0_4, s8 *, -0xB) = 4;
        M2C_FIELD(var_s0_4, s8 *, -7) = 0x66;
        M2C_FIELD(var_s0_4, s8 *, -0xA) = c80_4;
        M2C_FIELD(var_s0_4, s8 *, -9) = c80_4;
        M2C_FIELD(var_s0_4, s8 *, -8) = c80_4;
        M2C_FIELD(var_s0_4, u8 *, -2) = var_s1_3->f0;
        M2C_FIELD(var_s0_4, u8 *, -1) = var_s1_3->f1;
        M2C_FIELD(var_s0_4, s16 *, 2) = (s16) var_s1_3->f2;
        M2C_FIELD(var_s0_4, s16 *, 4) = (s16) var_s1_3->f3;
        M2C_FIELD(var_s0_4, s16 *, 0) = func_8008F7E0(0x100, 0x1F2);
        var_s3 += 0x14;
        var_s2 -= 1;
        var_s0_4 += 0x14;
        if (var_s2 != 0) {
            goto loop_12;
        }
    } while (var_s4_2 != 0);
    func_8006DAFC();
}
