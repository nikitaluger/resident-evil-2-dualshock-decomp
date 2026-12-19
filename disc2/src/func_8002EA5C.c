/* identical to func_8002EA40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800CFB36;
extern s16 D_800CFB38;
extern s16 D_800CFB3A;

u32 func_8002EA5C(s8 *pV0, u8 flg, s8 *pos) {
    u32 ck;
    u32 ret;
    s32 D5;
    s32 Dp;
    s32 Dv;

    ck = (flg << 3) & 0x3F8;
    Dp = *(s32 *)(pos - ck + 8) - D_800CFB36;
    Dv = *(s32 *)(pV0 - ck + 12) - D_800CFB36;
    if ((Dp ^ Dv) < 0) {
        ret = 0;
    } else {
        D5 = (*(s32 *)((s8 *)ck + (s32)pos) - *(s32 *)((s8 *)ck + (s32)pV0 + 4)) * Dv / (Dp + Dv);
        D5 += *(s32 *)((s8 *)ck + (s32)pV0 + 4);
        ret = (u32)(D5 - D_800CFB3A) < (u32)(D_800CFB38 - D_800CFB3A);
    }
    return ret;
}
