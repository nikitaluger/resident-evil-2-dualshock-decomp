/* identical to func_8004ED84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 isqrt(s32 arg0);

u32 scaCheckCircle(s32 *pPos, s32 R, u8 *pT_xz) {
    s32 Half;
    s32 Dx;
    s32 Dz;
    s32 Dist;
    s32 Lim;

    Half = *(u16 *)(pT_xz + 4) >> 1;
    Dx = pPos[0] - (*(s16 *)(pT_xz + 0) + Half);
    Dz = pPos[2] - (*(s16 *)(pT_xz + 2) + Half);
    Lim = Half + R;
    Dist = isqrt(Dx * Dx + Dz * Dz);
    return 0 < Lim - Dist;
}
