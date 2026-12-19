/* identical to func_8005922C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800CFDCC[];
s32 func_80050830(s32 *arg0, s32 *arg1, u16 arg2, u8 arg3);

u32 func_80059204(u8 *pSce) {
    u8 *pData;
    u8 **ppEm1;
    u8 **ppEm2;
    s32 Vec1[3];
    s32 Vec2[3];
    u32 Res;

    pData = *(u8 **)(pSce + 0x1C);
    ppEm1 = &D_800CFDCC[pData[1]];
    ppEm2 = &D_800CFDCC[pData[2]];
    Vec1[0] = *(s32 *)(*ppEm1 + 0x38);
    Vec1[1] = *(s32 *)(*ppEm1 + 0x3C);
    Vec1[2] = *(s32 *)(*ppEm1 + 0x40);
    Vec2[0] = *(s32 *)(*ppEm2 + 0x38);
    Vec2[1] = *(s32 *)(*ppEm2 + 0x3C);
    Vec2[2] = *(s32 *)(*ppEm2 + 0x40);
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 6;
    Res = func_80050830(Vec1, Vec2, *(u16 *)(pData + 4), pData[3]);
    return Res == 0;
}
