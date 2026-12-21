extern u16 gSceWorkVars;

/**
 * Copies 0x8E halfword entries into the special-item code table that ends at
 * gSceWorkVars, walking the source and destination backwards from their last
 * entry so the table is filled from its end down to its start.
 */
void loadSpecialItemCodeTable(u16 *src) {
    s32 count;
    u16 *dst;
    u16 *srcEnd;

    count = 0x8E;
    dst = &gSceWorkVars;
    srcEnd = src + 0x8E;
    do {
        dst--;
        srcEnd--;
        count--;
        *dst = *srcEnd;
    } while (count != 0);
}
