extern char D_800AAE40[];
extern char D_800AAE41[];
extern char D_800AAE42[];
extern char D_800AAE43[];
extern char gStatus[];
s32 getClut(s32 arg0, s32 arg1);

void func_80073250(void) {
    s32 __repair_entry_var_a0;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    u8 *var_s1;
    u8 *var_v1;

    var_s0 = 0x8019BC00;
    var_s1 = (u8 *)gStatus;
    temp_a3 = getClut(0x100, 0x1EB) & 0xFFFF;
    var_a0 = 0xC;
    do {
        var_a0 -= 4;
        var_a1 = 2;
        var_v1 = (u8 *)(var_s0 + 0xE);
__repair_entry_var_a0 = var_a0;
loop_2:
        *(u8 *)(var_v1 - 0xB) = 4;
        *(u8 *)(var_v1 - 7) = 0x64;
        *(u8 *)(var_v1 - 0xA) = 0x80;
        *(u8 *)(var_v1 - 9) = 0x80;
        *(u8 *)(var_v1 - 8) = 0x80;
        *(u8 *)(var_v1 - 2) = *(D_800AAE40 + __repair_entry_var_a0);
        *(u8 *)(var_v1 - 1) = *(D_800AAE41 + __repair_entry_var_a0);
        var_s0 += 0x14;
        *(s16 *)(var_v1 + 2) = *(D_800AAE42 + __repair_entry_var_a0);
        var_a1 -= 1;
        *(s16 *)(var_v1 + 4) = *(D_800AAE43 + __repair_entry_var_a0);
        *(s16 *)(var_v1 + 0) = temp_a3;
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_2;
        }
    } while (var_a0 != 0);
    *(u8 *)(var_s1 + 0xE) = 0;
    *(u8 *)(var_s1 + 0x29) = 0;
    *(u8 *)(var_s1 + 0x28) = 0x32;
    *(u8 *)(var_s1 + 0x1D) = 0;
    *(u8 *)(var_s1 + 0x1C) = 0;
    *(u8 *)(var_s1 + 0x1F) = 0;
    *(u8 *)(var_s1 + 0x1E) = 0;
}
