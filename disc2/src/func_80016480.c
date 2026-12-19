/* identical to func_80016480 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned int Off_x; unsigned int Half_x; unsigned char pad8[6]; unsigned char Be_flg; unsigned char padF[5]; void *pPos; unsigned char pad18[4]; unsigned int prim0_r0; unsigned char pad20[0x24]; unsigned int prim1_r0; unsigned char pad48[0x20]; } KAGE_WORK;
extern KAGE_WORK D_800CE650[];
void func_80016480(unsigned int *pK, unsigned int Off, unsigned int Half, unsigned int Color, void *pPos) {
    KAGE_WORK *pKw;
    int Left_cnt;
    pKw = D_800CE650;
    Left_cnt = 0x32;
    while (pKw->Be_flg != 0) {
        Left_cnt--;
        if (Left_cnt == 0) { break; }
        pKw++;
    }
    if (Left_cnt == 0) {
        *pK = 0;
    } else {
        *pK = (unsigned int) pKw;
        pKw->Be_flg = 5;
        pKw->pPos = pPos;
        if (Color != 0) {
            pKw->prim0_r0 = (pKw->prim0_r0 & 0xFF000000) | Color;
            pKw->prim1_r0 = (pKw->prim1_r0 & 0xFF000000) | Color;
        } else {
            pKw->prim0_r0 = (pKw->prim0_r0 & 0xFF000000) | 0x808080;
            pKw->prim1_r0 = (pKw->prim1_r0 & 0xFF000000) | 0x808080;
        }
        *(unsigned int *) &pKw->Off_x = Off;
        *(unsigned int *) &pKw->Half_x = Half;
    }
}
