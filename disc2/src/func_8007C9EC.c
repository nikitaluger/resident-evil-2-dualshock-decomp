/* identical to func_8007CA34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800EA208[];
void func_800845A0(s16 arg0, s32 arg1, s32 arg2);

void func_8007C9EC(s32 arg0, s16 arg1) {
    char *temp_s1;
    char *temp_addr;
    s32 temp_off;
    s32 temp_a2;
    s32 temp_s0;
    char *temp_s0_2;
    char *temp_v1;
    char *temp_v1_2;

    temp_off = arg0 << 0x10;
    temp_addr = D_800EA208;
    temp_s1 = (temp_off >> 0xE) + temp_addr;
    temp_s0 = arg1 * 0xB0;
    temp_a2 = *(s32 *)temp_s1 + temp_s0;
    func_800845A0((s16)(arg0 | (arg1 << 8)), temp_a2 + 0x5C, temp_a2 + 0x5E);
    temp_v1 = temp_s0 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1 + 0x98) &= ~1;
    temp_v1_2 = temp_s0 + *(s32 *)temp_s1;
    *(s32 *)(temp_v1_2 + 0x98) &= ~8;
    temp_s0_2 = temp_s0 + *(s32 *)temp_s1;
    *(s32 *)(temp_s0_2 + 0x98) |= 2;
}
