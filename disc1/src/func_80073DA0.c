extern u8 D_800AAF58[];
extern u8 D_800AAF59[];
extern u8 D_800AAF5A[];
extern u8 D_800AAF5B[];
extern u8 gStatus[];
s32 getClut(s32, s32);

void func_80073DA0(void) {
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    u8 *var_s0;
    u8 *var_s1;
    u8 *var_s2;
    u8 *var_v1;
    u8 *var_v0;
    s32 var_v1_2;
    s32 c4;
    s32 c64;
    s32 c80;
    s32 c5;
    s32 c2a;
    s32 c10;

    var_s1 = (u8 *)0x8019B200;
    var_s0 = (u8 *)0x8019B280;
    var_s2 = gStatus;
    temp_a3 = getClut(0, 0x1E4) & 0xFFFF;
    c4 = 4;
    c64 = 0x64;
    c80 = 0x80;
    var_a0 = 0x44;
    do {
        var_a0 -= 4;
        var_a1 = 2;
        var_v1 = var_s0 + 0xE;
    loop_2:
        *(u8 *)(var_v1 - 0xB) = c4;
        *(u8 *)(var_v1 - 7) = c64;
        *(u8 *)(var_v1 - 0xA) = c80;
        *(u8 *)(var_v1 - 9) = c80;
        *(u8 *)(var_v1 - 8) = c80;
        *(u8 *)(var_v1 - 2) = D_800AAF58[var_a0];
        *(u8 *)(var_v1 - 1) = D_800AAF59[var_a0];
        var_s0 += 0x14;
        *(s16 *)(var_v1 + 2) = D_800AAF5A[var_a0];
        var_a1 -= 1;
        *(s16 *)(var_v1 + 4) = D_800AAF5B[var_a0];
        *(s16 *)(var_v1 + 0) = temp_a3;
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_2;
        }
    } while (var_a0 != 0);

    var_v1_2 = 2;
    c5 = 5;
    c2a = 0x2A;
    c10 = 0x10;
    var_v0 = var_s1 + 6;
    do {
        var_v1_2 -= 1;
        *(u8 *)(var_v0 - 3) = c5;
        *(u8 *)(var_v0 + 1) = c2a;
        *(u8 *)(var_v0 - 2) = c10;
        *(u8 *)(var_v0 - 1) = c10;
        *(u8 *)(var_v0 + 0) = c10;
        var_v0 += 0x18;
    } while (var_v1_2 != 0);

    *(s16 *)(var_s2 + 0x38) = 7;
    *(s16 *)(var_s2 + 0x3A) = 0xAA;
}
