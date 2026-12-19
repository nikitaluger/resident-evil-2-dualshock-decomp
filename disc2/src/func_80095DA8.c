/* identical to func_80095DF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern void *(*D_800C396C)(void);

s32 func_80095DA8(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_v1;

    temp_v1 = D_800C396C();
    switch (arg1) {
    case 1:
        return temp_v1[0xE8];
    case 2:
        return *(u16 *)(temp_v1 + 0xE6);
    case 3:
        return temp_v1[0xE4];
    case 4:
        if (arg2 < 0) {
            return temp_v1[0xE3];
        }
        if (arg2 < (s32)temp_v1[0xE3]) {
            return *(u16 *)(*(s32 *)temp_v1 + arg2 * 2);
        }
        return 0;
    case 0x64:
        return *(s32 *)(temp_v1 + 0x4C);
    default:
        return 0;
    }
}
