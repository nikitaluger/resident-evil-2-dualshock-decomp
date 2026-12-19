void addPrimToList(void *, void *);
extern u8 gCbufId[];
extern u8 gStatus_Sub_rtn1;
extern u8 D_800D5C3C[];
extern u8 D_800D6BA8;

void func_80075E98(void) {
    s32 var_s1;
    s32 var_s5;
    s8 var_s3;
    s8 var_s4;
    void *temp_s6;
    void *var_s0;
    void *var_s2;
    s32 var_fp;
    u8 *var_s7;

    var_s2 = (void *)0x8019C000;
    var_s1 = 2;
    temp_s6 = (gCbufId[0] << 5) + (gCbufId - 0x23E4);
    if (gCbufId[0] != 0) {
        var_s2 = (void *)0x8019C014;
    }
    var_fp = 0x88;
    var_s7 = D_800D5C3C;
    var_s0 = (void *)((s8 *)var_s2 + 0xA);
    var_s5 = 0x187;
    var_s4 = 0x38;
    var_s3 = 0x30;
    do {
        var_s5 -= 0xBA;
        var_s4 -= 0x10;
        var_s1 -= 1;
        var_s3 -= 0x10;
        if (gStatus_Sub_rtn1 == (var_s1 + 4)) {
            *(s8 *)((s8 *)var_s0 + 2) = var_s3;
            *(s8 *)((s8 *)var_s0 + 3) = var_fp;
        } else {
            *(s8 *)((s8 *)var_s0 + 2) = var_s4;
            *(s8 *)((s8 *)var_s0 + 3) = var_fp;
        }
        *(s16 *)((s8 *)var_s0 - 2) = (s16) ((*(u16 *)var_s7 + var_s5) - 0xA);
        *(s16 *)((s8 *)var_s0 + 0) = (s16) (*(u16 *)(var_s7 + 2) + 0x36);
        addPrimToList(temp_s6, var_s2);
        var_s2 += 0x28;
        var_s0 = (void *)((s8 *)var_s0 + 0x28);
    } while (var_s1 != 0);
    addPrimToList(temp_s6, (void *)((gCbufId[0] * 0xC) + (s32)&D_800D6BA8));
}
