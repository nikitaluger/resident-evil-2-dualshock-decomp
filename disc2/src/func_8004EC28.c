/* identical to func_8004EC50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008D2AC(s32);

s32 func_8004EC28(void *arg0, s32 arg1, void *arg2) {
    s32 temp_lo;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    u32 temp_v1;

    temp_v1 = *(u16 *)((s8 *)arg2 + 4) >> 1;
    temp_s2 = *(s32 *)((s8 *)arg0 + 0x84) - (*(s16 *)((s8 *)arg2 + 0) + temp_v1);
    temp_lo = temp_s2 * temp_s2;
    temp_s1 = *(s32 *)((s8 *)arg0 + 0x8C) - (*(s16 *)((s8 *)arg2 + 2) + temp_v1);
    temp_s0 = temp_v1 + arg1;
    temp_v0 = func_8008D2AC(temp_lo + (temp_s1 * temp_s1));
    temp_s0 -= temp_v0;
    if (temp_s0 <= 0) {
        return 0;
    }
    *(s32 *)((s8 *)arg0 + 0x84) = *(s32 *)((s8 *)arg0 + 0x84) + (((temp_s2 + 8) * temp_s0) / temp_v0);
    *(s32 *)((s8 *)arg0 + 0x8C) = *(s32 *)((s8 *)arg0 + 0x8C) + (((temp_s1 + 8) * temp_s0) / temp_v0);
    return 1;
}
