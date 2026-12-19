/* identical to func_8001B934 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800108C8;
extern u16 D_80099708;
extern u8 D_8009970A;
extern u8 D_8009970B;
extern u16 D_80099710;
extern u8 D_80099712;
extern u8 D_80099713;
extern s32 D_8009ADB0;
extern s32 D_8009ADB4;
extern u8 D_8009B710;
extern s32 D_8009B83C;
extern s32 D_8009B840;
extern u8 D_8009C19C;
extern u8 D_800CFBB8;
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
u32 func_80012FB8(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);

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

    if (D_800CFBB8 == 0xD) {
        goto block_7;
    }
    m = D_800CFBB8;
    if (m < 0xE) {
        if (D_800CFBB8 == 0xB) {
            goto block_7;
        }
    } else {
        if (D_800CFBB8 == 0xE) {
            goto block_8;
        }
    }
    if (D_800CFBB8 & 1) {
        goto block_8;
    }
block_7:
    temp_v1_2 = arg0 * 8;
    D_800D52D4 = 0x1D5;
    var_a0 = 0x1D5;
    D_800D52C0 = *((s32 *)((s8 *)&D_8009ADB4 + temp_v1_2));
    var_t0 = *((s32 *)((s8 *)&D_8009ADB0 + temp_v1_2));
    D_800D52CC = var_t0;
    D_8009970B = *((u8 *)((s8 *)&D_8009B710 + arg0));
    var_v0 = (D_8009970A << 0x10) + D_80099708;
    var_v1 = *((u8 *)((s8 *)&D_8009B710 + arg0));
    D_800D52CC = var_t0 + var_v0;
    D_800D52D6 = var_v1;
    return func_80012FB8(var_a0, arg1, 3, &D_800108C8);
block_8:
    temp_v1 = arg0 * 8;
    D_800D52D4 = 0x1D6;
    var_a0_a1 = 0x1D6;
    D_800D52C0 = *((s32 *)((s8 *)&D_8009B840 + temp_v1));
    var_t0_a1 = *((s32 *)((s8 *)&D_8009B83C + temp_v1));
    D_800D52CC = var_t0_a1;
    D_80099713 = *((u8 *)((s8 *)&D_8009C19C + arg0));
    var_v0_a1 = (D_80099712 << 0x10) + D_80099710;
    var_v1_a1 = *((u8 *)((s8 *)&D_8009C19C + arg0));
    D_800D52CC = var_t0_a1 + var_v0_a1;
    D_800D52D6 = var_v1_a1;
    return func_80012FB8(var_a0_a1, arg1, 3, &D_800108C8);
}
