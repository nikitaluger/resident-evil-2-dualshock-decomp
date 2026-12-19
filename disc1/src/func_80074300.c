extern char D_800AB068[];
extern char D_800AB069[];
extern char D_800AB06A[];
extern char D_800AB06B[];
extern char gStatus[];
s32 getClut(s32 arg0, s32 arg1);

void func_80074300(void) {
  s32 __repair_entry_var_a0;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    u8 *var_s1;
    u8 *var_v1;

    var_s0 = 0x8019B800;
    var_s1 = (u8 *)gStatus;
    temp_a3 = getClut(0, 0x1E4) & 0xFFFF;
    var_a0 = 0x20;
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
        *(u8 *)(var_v1 - 2) = *(D_800AB068 + __repair_entry_var_a0);
        *(u8 *)(var_v1 - 1) = *(D_800AB069 + __repair_entry_var_a0);
        var_s0 += 0x14;
        *(s16 *)(var_v1 + 2) = *(D_800AB06A + __repair_entry_var_a0);
        var_a1 -= 1;
        *(s16 *)(var_v1 + 4) = *(D_800AB06B + __repair_entry_var_a0);
        *(s16 *)(var_v1 + 0) = temp_a3;
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_2;
        }
    } while (var_a0 != 0);
    *(s16 *)(var_s1 + 0x44) = 0x3B;
    *(s16 *)(var_s1 + 0x46) = 0x10;
    *(s8 *)(var_s1 + 0xE) = 2;
}
