/* identical to func_800973CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[4];
    u8 *f04;
    u8 pad08[0x18];
    u8 *f20;
    u8 pad24[0x22];
    u8 f46;
    u8 pad47[0x16];
    u8 f5D[6];
    u8 pad63[0x86];
    u8 fE9;
} S973CC;

s32 func_80097384(S973CC *p) {
    s32 i;
    s32 n;
    s32 k;
    s32 j;
    s32 lim;
    u8 *src;

    i = 0;
    if (p->fE9 != 0) {
        
        do {
            src = p->f20;
            n = 0;
            k = 5;
            do {
                if (*src++ == i) {
                    n++;
                }
                k--;
            } while (k >= 0);
            do { lim = p->f04[i * 5 + 2]; } while (0);
            src = p->f20;
            do { k = 0; } while (0);
            if (lim == 0) {
                lim = 1;
            }
            do {
                if (*src++ == i) {
                    if (n < lim) {
                        p->f5D[k] = -1;
                        n--;
                    } else {
                        p->f5D[k] = i;
                    }
                }
                k++;
            } while (k < 6);
            i++;
            
        } while (i < p->fE9);
    }
    p->f46 = 0xFE;
    return 0;
}
