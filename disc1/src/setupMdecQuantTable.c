void mdecLoadQuantTable(s32 *pCtrl, u32 ctrl);

/**
 * Sets MDEC quant-table control flags from a bitmask and loads the quant table:
 * bit 0 clears 0x08000000 / sets 0xF7FFFFFF, bit 1 sets 0x02000000 / clears 0xFDFFFFFF,
 * then writes the masked value back via mdecLoadQuantTable.
 */
void setupMdecQuantTable(s32 *pCtrl, s32 flags) {
    if (flags & 1) {
        *pCtrl &= 0xF7FFFFFF;
    } else {
        *pCtrl |= 0x08000000;
    }
    if (flags & 2) {
        *pCtrl |= 0x02000000;
    } else {
        *pCtrl &= 0xFDFFFFFF;
    }
    mdecLoadQuantTable(pCtrl, (u32)(u16)*pCtrl);
}
