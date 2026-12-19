extern char D_800AAE70[];
extern char D_800AAE71[];
extern char D_800AAE72[];
extern char D_800AAE73[];
extern char gStatus[];
s32 getClut(s32 arg0, s32 arg1);

void func_80073578(void) {
    s32 __repair_entry_var_a0;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    u8 *var_v1;
    u8 *p;
    u8 temp_v1;

    var_s0 = 0x8019BD00;
    temp_a3 = getClut(0x100, 0x1EB) & 0xFFFF;
    p = (u8 *)gStatus;
    var_a0 = 8;
    do {
        var_a0 -= 4;
        var_a1 = 2;
        var_v1 = (u8 *)(var_s0 + 0xE);
__repair_entry_var_a0 = var_a0;
loop_2:
        *(u8 *)(var_v1 - 0xB) = 4;
        *(u8 *)(var_v1 - 7) = 0x64;
        do { *(u8 *)(var_v1 - 0xA) = 0x80;
        *(u8 *)(var_v1 - 9) = 0x80;
        *(u8 *)(var_v1 - 8) = 0x80;
        *(u8 *)(var_v1 - 2) = *(D_800AAE70 + __repair_entry_var_a0);
        *(u8 *)(var_v1 - 1) = *(D_800AAE71 + __repair_entry_var_a0);
        var_s0 += 0x14;
        *(s16 *)(var_v1 + 2) = *(D_800AAE72 + __repair_entry_var_a0);
        var_a1 -= 1;
        *(s16 *)(var_v1 + 4) = *(D_800AAE73 + __repair_entry_var_a0);
        *(s16 *)(var_v1 + 0) = temp_a3; } while (0);
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_2;
        }
    } while (var_a0 != 0);

    temp_v1 = p[0xE];
    p[0x2B] = 0;
    p[0x2A] = 0x50;
    p[0x21] = 0;
    p[0x20] = 0;
    p[0x23] = 0;
    p[0x22] = 0;
    p[0xF] = temp_v1;
}
