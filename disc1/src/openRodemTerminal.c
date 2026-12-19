typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

void func_8003A8CC(void *, void *);
M2C_UNK TaskSleep(M2C_UNK);
s32 func_8003A148(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK clearRodemConsole();
M2C_UNK flushRodemText(M2C_UNK);
M2C_UNK stageSoundEffect(M2C_UNK, M2C_UNK);
extern M2C_UNK D_800A2708;
extern u8 D_800CFBF2[];
extern s8 D_800D4237;
extern s8 gMainVloop;
extern s8 D_800DFC1B;
extern void *gRodemWorkBuf;

void openRodemTerminal(s32 arg0, s32 arg1) {
    M2C_UNK *var_s1;
    s32 var_s0;
    u32 var_s2;
    void *temp_s3;

    temp_s3 = gRodemWorkBuf;
    gMainVloop = 0;
    clearRodemConsole();
    var_s2 = 0;
    var_s1 = &D_800A2708;
    var_s0 = 0x300;
    do {
        func_8003A8CC(temp_s3 + var_s0, var_s1);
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
    M2C_FIELD(temp_s3, u8 *, 0x2DD) = (u8) D_800CFBF2[0];
    D_800CFBF2[0] = arg0;
    D_800DFC1B = 1;
    TaskSleep(1);
    if (arg1 != 0) {
        stageSoundEffect(0x02060000, 0);
        D_800D4237 = 0;
loop_4:
        if (func_8003A148(0xC, 0xA, 0xFC, 0x8B) != 0) {
            flushRodemText(0x16C);
            TaskSleep(1);
            goto loop_4;
        }
    }
}
