extern char D_800AB0F0[];
extern u8 D_800AB0F1[];
extern char D_800AB0F2[];
extern char D_800AB0F3[];
extern char gStatus[];
extern u8 D_800CFC00;
s32 getClut(s32 arg0, s32 arg1);

void func_80074A94(void) {
    s32 __repair_entry_var_a0;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    s32 var_i;
    s32 var_s0;
    u8 *var_s1;
    u8 *var_v1;

    var_s0 = 0x8019AC00;
    var_s1 = (u8 *)gStatus;
    temp_a3 = getClut(0, 0x1E4) & 0xFFFF;
    var_i = 7;
    if (D_800CFC00 >= 0xE) {
        D_800AB0F1[0] = 0x3C;
    } else {
        D_800AB0F1[0] = 0x1E;
    }
    var_a0 = var_i * 4;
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
        *(u8 *)(var_v1 - 2) = *(D_800AB0F0 + __repair_entry_var_a0);
        *(u8 *)(var_v1 - 1) = *(D_800AB0F1 + __repair_entry_var_a0);
        var_s0 += 0x14;
        *(s16 *)(var_v1 + 2) = *(D_800AB0F2 + __repair_entry_var_a0);
        var_a1 -= 1;
        *(s16 *)(var_v1 + 4) = *(D_800AB0F3 + __repair_entry_var_a0);
        *(s16 *)(var_v1 + 0) = temp_a3;
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_2;
        }
    } while (var_a0 != 0);
    *(s16 *)(var_s1 + 0x34) = 0xDC;
    *(s16 *)(var_s1 + 0x36) = 0x46;
}
