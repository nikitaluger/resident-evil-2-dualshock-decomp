/* identical to func_80055008 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32 arg0, u32 arg1);
extern s32 D_800A78A4;
extern s32 D_800A790C;
extern u8 D_800CC1A0[];
extern u8 D_800D41E8;
extern s16 D_800D47D4;

s32 func_80054FE0(void *arg0) {
char __repair_stack_padding[8];
    s32 var_a0;
    s32 temp_s2;
    u16 temp_a1;
    u8 temp_s1;
    u8 *var_s3;
    void *temp_s0;
    void *temp_v0;
    void *temp_v1;

    temp_s0 = *(void **)((s8 *)arg0 + 0x1C);
    *(u8 *)((u8 *)temp_s0 + 3) |= 0x80;
    temp_a1 = *(u16 *)((s8 *)temp_s0 + 0x1A);
    temp_s2 = *(u8 *)((s8 *)temp_s0 + 0x1C);
    *(void **)((s8 *)arg0 + 0x1C) = (s8 *)temp_s0 + 0x1E;
    temp_s1 = *(u8 *)((s8 *)temp_s0 + 1);
    var_s3 = D_800CC1A0;
    temp_v1 = (void *)((temp_s1 * 4) + var_s3);
    if (*(void **)((s8 *)temp_v1 + 0x2370) == NULL) {
        D_800D41E8 += 1;
    }
    *(void **)((s8 *)temp_v1 + 0x2370) = (s8 *)temp_s0 + 2;
    if (D_800D47D4 >= 4) {
        var_a0 = D_800A790C;
    } else {
        var_a0 = D_800A78A4;
    }
    if (func_80077318(var_a0, temp_a1) != 0) {
        *(s8 *)(*(void **)(((temp_s1 * 4) + var_s3) + 0x2370)) = 0;
        if (temp_s2 < 0x20U) {
            temp_v0 = var_s3 + (temp_s2 * 0x1F8);
            *(s32 *)((s8 *)temp_v0 + 0x413C) = 0x80000000;
            *(s8 *)((s8 *)temp_v0 + 0x4281) = 0;
        }
    } else if (temp_s2 < 0x20U) {
        temp_s1 = *(u8 *)((s8 *)temp_s0 + 0x1D);
        temp_v1 = var_s3 + (temp_s2 * 0x1F8);
        *(u8 *)((s8 *)temp_v1 + 0x4281) = temp_s1;
        if (temp_s1 & 2) {
            *(s32 *)((s8 *)temp_v1 + 0x413C) = 0x80000000;
        }
    }
    return 1;
}
