/* identical to func_800537FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 func_800537D4(u8 *pSce) {
    s32 Sub_ctr;
    u8 *D0;
    s32 Ifel_ctr;

    Sub_ctr = *(s8 *)(pSce + 2);
    if (Sub_ctr != 0) {
        Sub_ctr--;
        D0 = *(u8 **)(pSce + 0x144 + Sub_ctr * 4);
        Ifel_ctr = *(s8 *)((pSce + Sub_ctr) + 4);
        *(s8 *)(pSce + 2) = Sub_ctr;
        *(u8 **)(pSce + 0x1C) = D0;
        *(u8 **)(pSce + 0x140) = pSce + ((Sub_ctr << 5) + 0xC0) + ((Ifel_ctr * 4) + 4);
        return 1;
    }
    pSce[1] = 0;
    return 2;
}
