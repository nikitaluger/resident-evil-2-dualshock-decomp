extern volatile s32 *pMdecInDmaChcr;
extern volatile s32 *pMdecOutDmaChcr;
extern volatile s32 *pMdecCtrl;
extern s32 mdecLumaQuantTable;
extern s32 mdecChromaQuantTable;
extern s32 gMdecBadOptionFmt;
void mdecLoadQuantTable(s32 *table, u32 size);
s32 biosA0Printf(s32 *fmt, s32 arg);

/**
 * Resets the MDEC. Mode 0 resets and loads the default luma/chroma quantization tables; mode 1 resets only.
 * Unknown modes print a bad-option diagnostic.
 */
void DecDCTReset(s32 mode) {
    switch (mode) {
        case 0: {
            s32 *table;
            u32 size;
            *pMdecCtrl = 0x80000000;
            *pMdecInDmaChcr = 0;
            table = &mdecLumaQuantTable;
            *pMdecOutDmaChcr = 0;
            size = 0x20;
            *pMdecCtrl = 0x60000000;
            mdecLoadQuantTable(table, size);
            mdecLoadQuantTable(&mdecChromaQuantTable, 0x20U);
        }
            return;
        case 1: {
            s32 temp;

            *pMdecCtrl = 0x80000000;
            *pMdecInDmaChcr = 0;
            *pMdecOutDmaChcr = 0;
            temp = *pMdecOutDmaChcr;
            *pMdecCtrl = 0x60000000;
            return;
        }
    }
    biosA0Printf(&gMdecBadOptionFmt, mode);
}
