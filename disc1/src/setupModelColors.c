extern u8 D_800D7532[];
void applyPartsClut(u32 arg0, u8 *arg1);
void func_800358F0(u32 arg0, u8 *arg1);

void setupModelColors(void) {
    volatile s32 Rsv[2];
    u32 D0;
    u32 i;
    u8 *pCcp;
    u8 temp_v1;
    u8 *pCcol;

    pCcol = D_800D7532;
    D0 = *pCcol;
    i = 0;
    if (D0 != 0) {
        pCcp = pCcol - 0x8EA;
        do {
            temp_v1 = *pCcp;
            if ((temp_v1 & 0x80) != 0) {
                applyPartsClut(i, pCcp);
            } else if ((temp_v1 & 0x40) != 0) {
                func_800358F0(i, pCcp);
            }
            i++;
            pCcp += 0x4C;
        } while (i < D0);
    }
}
