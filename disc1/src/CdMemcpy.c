/* identical to func_8008BCF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
/* Copies up to 4 bytes from src to dst; if src is NULL, writes 0 to *dst instead. */ void CdMemcpy(u8 *dst, u8 *src) {
    s32 count;
    u8 *pDst;
    u8 *pSrc;
    u8 byte;

    pDst = dst;
    pSrc = src;
    if (pSrc != NULL) {
        count = 0;
        if (pDst != NULL) {
            do {
                byte = *pSrc;
                pSrc += 1;
                count += 1;
                *pDst = byte;
                pDst += 1;
            } while (count < 4);
        }
    } else if (pDst != NULL) {
        *pDst = 0;
    }
}
