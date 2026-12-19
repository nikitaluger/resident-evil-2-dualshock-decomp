s32 addPrimToList();
extern u16 D_800AAF9C[];
extern u16 D_800AAF9E[];
extern u8 gCbufId[];
extern s16 D_800D5C28;
extern s16 D_800D5C2A;
extern u8 D_800D6A70[];

void func_80073ED0(void) {
    s32 temp_s3;
    s32 temp_s4;
    s16 temp_v0;
    s16 temp_v1;
    s32 var_s0;
    void *temp_a1;
    void *temp_s5;
    u8 *temp_x;
    register u8 *temp_v0p;
    u8 *var_s1;
    u8 *var_s2;
    u8 *var_s6;

    var_s6 = (u8 *)0x8019B200;
    var_s2 = (u8 *)0x8019B280;
    temp_s3 = D_800D5C28;
    temp_s4 = D_800D5C2A;
    temp_s5 = (void *)(((&gCbufId[0]) - 0x23E0) + (gCbufId[0] << 5));
    if (gCbufId[0] != 0) {
        var_s6 = (u8 *)0x8019B218;
        var_s2 = (u8 *)0x8019B294;
    }
    var_s1 = var_s2 + 0xA;
    var_s0 = 0x44;
    do {
        var_s0 -= 4;
        *(s16 *)(var_s1 - 2) = (s16)(*(u16 *)((u8 *)D_800AAF9C + var_s0) + temp_s3);
        *(s16 *)(var_s1) = (s16)(*(u16 *)((u8 *)D_800AAF9E + var_s0) + temp_s4);
        addPrimToList(temp_s5, var_s2);
        var_s2 += 0x28;
        var_s1 += 0x28;
    } while (var_s0 != 0);
    *(s16 *)(var_s6 + 8) = temp_s3;
    *(s16 *)(var_s6 + 0xA) = temp_s4;
    *(s16 *)(var_s6 + 0xC) = temp_s3 + 0xD4;
    *(s16 *)(var_s6 + 0xE) = temp_s4;
    *(s16 *)(var_s6 + 0x10) = temp_s3;
    *(s16 *)(var_s6 + 0x12) = temp_s4 + 0x35;
    *(s16 *)(var_s6 + 0x14) = temp_s3 + 0xD4;
    *(s16 *)(var_s6 + 0x16) = temp_s4 + 0x35;
    addPrimToList(temp_s5, var_s6);
    addPrimToList(temp_s5, (gCbufId[0] * 0xC) + D_800D6A70);
}
