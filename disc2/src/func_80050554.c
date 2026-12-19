/* identical to func_8005057C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80050554(s32 Dir, s16 *pSca_dat) {
    switch (Dir) {
        case 0:
            return pSca_dat[0] + ((u16 *)pSca_dat)[2];
        case 1:
            return pSca_dat[1];
        case 2:
            return pSca_dat[0];
        case 3:
            return pSca_dat[1] + ((u16 *)pSca_dat)[3];
    }
}
