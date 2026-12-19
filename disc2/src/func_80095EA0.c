/* identical to func_80095EE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern void *(*D_800C396C)(void);
u8 func_80095EA0(s32 arg0, s32 arg1, s32 arg2) {
    u8 *pad;
    u8 *act;
    pad = D_800C396C();
    if (arg1 < 0) {
        return pad[0xE9];
    }
    if (arg1 < (s32)pad[0xE9]) {
        act = *(u8 **)(pad + 4) + arg1 * 5;
        switch (arg2 - 1) {
        case 0: return act[0];
        case 1: return act[1];
        case 2: return act[2];
        case 3: return act[3];
        case 4: return act[4];
        }
    }
    return 0;
}
