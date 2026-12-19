/* identical to func_80074E80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800AB0E4[];
extern u8 D_800AB0E5[];
extern u8 D_800AB0E6[];
extern u8 D_800AB0E7[];
s32 func_8008F7E0(s32 arg0, s32 arg1);

void func_80074E38(void) {
  s32 __repair_entry_var_a0;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    u8 *var_v1;

    var_s0 = 0x8019A600;
    temp_a3 = func_8008F7E0(0, 0x1E4) & 0xFFFF;
    var_a0 = 0x1C;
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
        *(u8 *)(var_v1 - 2) = *(D_800AB0E4 + __repair_entry_var_a0);
        *(u8 *)(var_v1 - 1) = *(D_800AB0E5 + __repair_entry_var_a0);
        var_s0 += 0x14;
        *(s16 *)(var_v1 + 2) = *(D_800AB0E6 + __repair_entry_var_a0);
        var_a1 -= 1;
        *(s16 *)(var_v1 + 4) = *(D_800AB0E7 + __repair_entry_var_a0);
        *(s16 *)(var_v1 + 0) = temp_a3;
        var_v1 += 0x14;
        if (var_a1 != 0) {
            goto loop_2;
        }
    } while (var_a0 != 0);
}
