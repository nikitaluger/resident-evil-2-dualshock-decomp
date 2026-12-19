extern u8 D_800108C8;
extern u16 D_80099750;
extern u8 D_80099752;
extern u8 D_80099753;
extern u16 D_80099758;
extern u8 D_8009975A;
extern u8 D_8009975B;
extern s32 D_8009ADF4;
extern s32 D_8009ADF8;
extern u8 D_8009B754;
extern s32 D_8009B880;
extern s32 D_8009B884;
extern u8 D_8009C1E0;
extern u8 D_800CFC00;
extern s32 D_800D5308;
extern s32 D_800D5314;
extern s16 D_800D531C;
extern u8 D_800D531E;
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);

u32 func_8001B934(s32 arg0, u32 *arg1) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t0;
    s32 var_v0;
    u8 var_v1;
    s32 var_a0;
    s32 var_t0_a1;
    s32 var_v0_a1;
    u8 var_v1_a1;
    s32 var_a0_a1;
    s32 m;

    if (D_800CFC00 == 0xD) {
        goto block_7;
    }
    m = D_800CFC00;
    if (m < 0xE) {
        if (D_800CFC00 == 0xB) {
            goto block_7;
        }
    } else {
        if (D_800CFC00 == 0xE) {
            goto block_8;
        }
    }
    if (D_800CFC00 & 1) {
        goto block_8;
    }
block_7:
    temp_v1_2 = arg0 * 8;
    D_800D531C = 0x1D5;
    var_a0 = 0x1D5;
    D_800D5308 = *((s32 *)((s8 *)&D_8009ADF8 + temp_v1_2));
    var_t0 = *((s32 *)((s8 *)&D_8009ADF4 + temp_v1_2));
    D_800D5314 = var_t0;
    D_80099753 = *((u8 *)((s8 *)&D_8009B754 + arg0));
    var_v0 = (D_80099752 << 0x10) + D_80099750;
    var_v1 = *((u8 *)((s8 *)&D_8009B754 + arg0));
    D_800D5314 = var_t0 + var_v0;
    D_800D531E = var_v1;
    return CdRead(var_a0, arg1, 3, &D_800108C8);
block_8:
    temp_v1 = arg0 * 8;
    D_800D531C = 0x1D6;
    var_a0_a1 = 0x1D6;
    D_800D5308 = *((s32 *)((s8 *)&D_8009B884 + temp_v1));
    var_t0_a1 = *((s32 *)((s8 *)&D_8009B880 + temp_v1));
    D_800D5314 = var_t0_a1;
    D_8009975B = *((u8 *)((s8 *)&D_8009C1E0 + arg0));
    var_v0_a1 = (D_8009975A << 0x10) + D_80099758;
    var_v1_a1 = *((u8 *)((s8 *)&D_8009C1E0 + arg0));
    D_800D5314 = var_t0_a1 + var_v0_a1;
    D_800D531E = var_v1_a1;
    return CdRead(var_a0_a1, arg1, 3, &D_800108C8);
}
