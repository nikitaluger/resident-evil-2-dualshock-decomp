/* identical to func_8003B7E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

void func_8003A8E8(void *, void *);
M2C_UNK func_80031FB0(M2C_UNK);
s32 func_8003A164(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8003A684();
M2C_UNK func_8003A7B0(M2C_UNK);
M2C_UNK func_8005BA00(M2C_UNK, M2C_UNK);
extern M2C_UNK D_800A26C4;
extern u8 D_800CFBAA[];
extern s8 D_800D41EF;
extern s8 D_800DFBD2;
extern s8 D_800DFBD3;
extern void *D_800EA1F4;

void func_8003B804(s32 arg0, s32 arg1) {
    M2C_UNK *var_s1;
    s32 var_s0;
    u32 var_s2;
    void *temp_s3;

    temp_s3 = D_800EA1F4;
    D_800DFBD2 = 0;
    func_8003A684();
    var_s2 = 0;
    var_s1 = &D_800A26C4;
    var_s0 = 0x300;
    do {
        func_8003A8E8(temp_s3 + var_s0, var_s1);
        var_s1 += 4;
        var_s2 += 1;
        var_s0 += 0x10;
    } while (var_s2 < 0x16CU);
    M2C_FIELD(temp_s3, s8 *, 0x2DA) = 0x40;
    M2C_FIELD(temp_s3, s8 *, 3) = 0;
    M2C_FIELD(temp_s3, s8 *, 2) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x2D5) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x2D8) = 0;
    M2C_FIELD(temp_s3, s8 *, 0x2DB) = 4;
    M2C_FIELD(temp_s3, s8 *, 0x2DC) = 0;
    M2C_FIELD(temp_s3, u8 *, 0x2DD) = (u8) D_800CFBAA[0];
    D_800CFBAA[0] = arg0;
    D_800DFBD3 = 1;
    func_80031FB0(1);
    if (arg1 != 0) {
        func_8005BA00(0x02060000, 0);
        D_800D41EF = 0;
loop_4:
        if (func_8003A164(0xC, 0xA, 0xFC, 0x8B) != 0) {
            func_8003A7B0(0x16C);
            func_80031FB0(1);
            goto loop_4;
        }
    }
}
