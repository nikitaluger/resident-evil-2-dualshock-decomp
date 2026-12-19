/* identical to func_8001D240 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_8001D180 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern char D_800D8CA8[];

void func_8001D240(s32 arg0, s32 arg1, s16 arg2, s16 arg3, void *arg4) {
    u32 i;
    s8 *pEsp;

    i = 0;
    if (arg4 != NULL) {
        arg0 &= 0xFF;
        arg1 &= 0xFF;
        for (; i < 96; i++) {
            pEsp = (s8 *)D_800D8CA8 + i * 0x7C;
            if ((*(u8 *)(pEsp + 0x1C) == arg0) && (*(u8 *)(pEsp + 0x1E) == arg1) && (*(void **)(pEsp + 0x6C) == arg4)) {
                *(s16 *)(pEsp + 6) = arg2;
                *(s16 *)(pEsp + 0x12) = arg3;
            }
        }
        return;
    }
    arg0 &= 0xFF;
    arg1 &= 0xFF;
    for (; i < 96; i++) {
        pEsp = (s8 *)D_800D8CA8 + i * 0x7C;
        if ((*(u8 *)(pEsp + 0x1C) == arg0) && (*(u8 *)(pEsp + 0x1E) == arg1)) {
            *(s16 *)(pEsp + 6) = arg2;
            *(s16 *)(pEsp + 0x12) = arg3;
        }
    }
}
