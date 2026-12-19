s32 func_8005057C(s32 Dir, s16 *pSca_dat) {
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
