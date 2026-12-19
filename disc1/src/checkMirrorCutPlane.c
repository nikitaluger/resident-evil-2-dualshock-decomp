extern s16 gMirrorPlanePos;
extern s16 D_800CFB80;
extern s16 D_800CFB82;

u32 checkMirrorCutPlane(s8 *pV0, u8 flg, s8 *pos) {
    u32 ck;
    u32 ret;
    s32 D5;
    s32 Dp;
    s32 Dv;

    ck = (flg << 3) & 0x3F8;
    Dp = *(s32 *)(pos - ck + 8) - gMirrorPlanePos;
    Dv = *(s32 *)(pV0 - ck + 12) - gMirrorPlanePos;
    if ((Dp ^ Dv) < 0) {
        ret = 0;
    } else {
        D5 = (*(s32 *)((s8 *)ck + (s32)pos) - *(s32 *)((s8 *)ck + (s32)pV0 + 4)) * Dv / (Dp + Dv);
        D5 += *(s32 *)((s8 *)ck + (s32)pV0 + 4);
        ret = (u32)(D5 - D_800CFB82) < (u32)(D_800CFB80 - D_800CFB82);
    }
    return ret;
}
