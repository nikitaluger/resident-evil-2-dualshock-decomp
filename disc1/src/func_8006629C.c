extern u8 D_800A8D00[];
extern u8 D_800D4874;
void setFlagBit(s32 arg0, u32 arg1);
s32 updateClimbMove(u8 *arg0);

void func_8006629C(u8 *arg0) {
    s32 var_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = arg0[6];
    if (temp_v1 != 0)
    {
        if (temp_v1 != 1)
        {
            return;
        }
        goto block_6;
    }
    temp_v1_2 = arg0[8];
    if (temp_v1_2 >= 0x10U)
    {
        var_v0 = temp_v1_2 - 0x40;
    }
    else
    {
      var_v0 = temp_v1_2 + 0x10;
    }
    do { var_v0 = var_v0 * 2; } while (0);
    var_v0 = -*(D_800A8D00 + (var_v0));
    *(s32 *)(arg0 + 0x144) = var_v0;
    var_v0 = 0x70001;
    *(s32 *)(arg0 + 0x14C) = var_v0;
    *(s16 *)(arg0 + 0x148) = 0;
    arg0[6] = 1;
block_6:
    if (updateClimbMove(arg0) & 0xFF)
    {
        setFlagBit((s32)&D_800D4874, arg0[0x1CB]);
        arg0[5] = 6;
        arg0[6] = 0;
        if (*(u16 *)(arg0 + 0x1CC) & 4)
        {
            arg0[5] = 8;
            arg0[6] = 2;
        }
    }
}
