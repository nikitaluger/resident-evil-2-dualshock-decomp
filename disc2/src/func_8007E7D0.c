/* identical to func_8007E818 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800EA208[];

void func_8007E7D0(s32 arg0, s16 arg1) {
    char *temp_s1;
    char *temp_addr;
    s32 temp_off;
    s32 temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a3;
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;

    temp_off = arg0 << 0x10;
    temp_addr = D_800EA208;
    temp_s1 = (temp_off >> 0xE) + temp_addr;
    temp_a2 = arg1 * 0xB0;
    temp_a3 = *(s32 *)temp_s1 + temp_a2;
    *(s8 *)(temp_a3 + 0x20) = 1;
    *(s8 *)(temp_a3 + 0x21) = 0;
    temp_v1 = temp_a2 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1 + 0x98) &= ~0x100;
    temp_v1_2 = temp_a2 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1_2 + 0x98) &= ~8;
    temp_v1_3 = temp_a2 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1_3 + 0x98) &= ~2;
    temp_v1_4 = temp_a2 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1_4 + 0x98) &= ~4;
    temp_v1_5 = temp_a2 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1_5 + 0x98) &= ~0x200;
    *(s8 *)(temp_a3 + 0x14) = 1;
    *(s32 *)(temp_a3 + 0) = *(s32 *)(temp_a3 + 4);
    temp_a2_2 = temp_a2 + *(s32 *)temp_s1;
    *(s32 *)(temp_a2_2 + 0x98) |= 1;
}
