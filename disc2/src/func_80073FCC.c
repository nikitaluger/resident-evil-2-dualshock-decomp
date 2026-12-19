/* identical to func_80074014 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 D_800AAF9C[];
extern u8 D_800AAF9D[];
extern u8 D_800AAF9E[];
extern u8 D_800AAF9F[];
extern u8 D_800D5BA8[];
s32 func_8008F7E0(s32, s32);

void func_80073FCC(s32 arg0) {
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    u8 *var_s0;
    u8 *var_s1;
    u8 *var_s3;
    u8 *var_v1;
    u8 *var_v0;
    s32 var_v1_2;
    s32 temp_count;
    s32 const4;
    s32 const64;
    s32 const80;
    s32 const5;
    s32 const2A;
    s32 const10;
    s32 const40;

    var_s0 = (u8 *)0x80198C00;
    var_s1 = (u8 *)0x80198C80;
    var_s3 = D_800D5BA8;
    temp_a3 = func_8008F7E0(0, 0x1E4) & 0xFFFF;
    temp_count = 6;
    if (arg0 != 0) {
        temp_count = 0x11;
    }
    const4 = 4;
    const64 = 0x64;
    const80 = 0x80;
    var_a0 = temp_count * 4;
    do {
        var_a0 -= 4;
        var_a1 = 2;
        var_v1 = var_s1 + 0xE;
        do {
            *(u8 *)(var_v1 - 0xB) = const4;
            *(u8 *)(var_v1 - 7) = const64;
            *(u8 *)(var_v1 - 0xA) = const80;
            *(u8 *)(var_v1 - 9) = const80;
            *(u8 *)(var_v1 - 8) = const80;
            *(u8 *)(var_v1 - 2) = D_800AAF9C[var_a0];
            *(u8 *)(var_v1 - 1) = D_800AAF9D[var_a0];
            var_s1 += 0x14;
            *(s16 *)(var_v1 + 2) = D_800AAF9E[var_a0];
            var_a1 -= 1;
            *(s16 *)(var_v1 + 4) = D_800AAF9F[var_a0];
            *(s16 *)(var_v1 + 0) = temp_a3;
            var_v1 += 0x14;
        } while (var_a1 != 0);
    } while (var_a0 != 0);

    var_v1_2 = 2;
    const5 = 5;
    const2A = 0x2A;
    const10 = 0x10;
    const40 = 0x40;
    var_v0 = var_s0 + 6;
    do {
        var_v1_2 -= 1;
        *(u8 *)(var_v0 - 3) = const5;
        *(u8 *)(var_v0 + 1) = const2A;
        *(u8 *)(var_v0 - 2) = const10;
        *(u8 *)(var_v0 - 1) = const40;
        *(u8 *)(var_v0 + 0) = const10;
        var_v0 += 0x18;
    } while (var_v1_2 != 0);

    *(s16 *)(var_s3 + 0x4C) = 7;
    *(s16 *)(var_s3 + 0x4E) = 0x4E;
}
