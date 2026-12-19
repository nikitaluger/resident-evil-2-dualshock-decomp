/* identical to func_8007A188 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800EA208[];

void func_8007A140(s32 arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 temp_v1;
    s32 var_v1;
    u8 *temp_a0;

    temp_a0 = *(u8 **)((char *)&D_800EA208 + ((arg0 << 0x10) >> 0xE)) + arg1 * 0xB0;
    temp_v1 = *(s32 *)(temp_a0 + 0x98);
    if (!(temp_v1 & 4)) {
        if (!(temp_v1 & 0x100)) {
            if (arg2 != 0) {
        var_v1 = (arg2 >= 0) ? arg2 : -arg2;
        *(s16 *)(temp_a0 + 0x48) = arg2;
        *(s32 *)(temp_a0 + 0x9C) = arg3;
        *(s16 *)(temp_a0 + 0x4A) = arg2;
        *(s32 *)(temp_a0 + 0xA0) = arg3;
        if (arg3 >= var_v1) {
            *(s16 *)(temp_a0 + 0x4C) = arg3 / var_v1;
            return;
        }
        *(s16 *)(temp_a0 + 0x4C) = -(var_v1 / arg3);
            }
        }
    }
}
