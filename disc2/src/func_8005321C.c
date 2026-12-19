/* identical to func_80053244 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D74EA[];
void func_800357F4(u32 arg0, u8 *arg1);
void func_8003590C(u32 arg0, u8 *arg1);

void func_8005321C(void) {
    volatile s32 Rsv[2];
    u32 D0;
    u32 i;
    u8 *pCcp;
    u8 temp_v1;
    u8 *pCcol;

    pCcol = D_800D74EA;
    D0 = *pCcol;
    i = 0;
    if (D0 != 0) {
        pCcp = pCcol - 0x8EA;
        do {
            temp_v1 = *pCcp;
            if ((temp_v1 & 0x80) != 0) {
                func_800357F4(i, pCcp);
            } else if ((temp_v1 & 0x40) != 0) {
                func_8003590C(i, pCcp);
            }
            i++;
            pCcp += 0x4C;
        } while (i < D0);
    }
}
