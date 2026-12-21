/* identical to func_80095900 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 g_rcntBase;

u16 func_800958B8(s32 arg0) {
    s32 temp_v1;
    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 3) {
        return 0U;
    }
    temp_v1 <<= 4;
    temp_v1 += g_rcntBase + (arg0 & ~arg0);
    return *(u16 *)temp_v1;
}
