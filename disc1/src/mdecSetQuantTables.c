void mdecLoadQuantTable(s32 *, u32);
extern s32 mdecLumaQuantTable;
extern s32 mdecLumaQuantData;
extern s32 mdecChromaQuantData;
extern s32 mdecChromaQuantTable;

/**
 * Copies two 16-word quantization tables (luma then chroma) from quantTables into the MDEC table
 * buffers, then re-uploads the quantization tables and the IDCT scale table to the MDEC. Returns the
 * source pointer.
 */
s32 *mdecSetQuantTables(s32 *quantTables) {
    s32 *src = quantTables;
    s32 *dst = &mdecLumaQuantData;
    s32 count = 0xF;
    s32 value;

    do {
        value = *src;
        src += 1;
        count -= 1;
        *dst = value;
        dst += 1;
    } while (count != -1);
    dst = &mdecChromaQuantData;
    src = quantTables + 0x10;
    count = 0xF;
    do {
        value = *src;
        src += 1;
        count -= 1;
        *dst = value;
        dst += 1;
    } while (count != -1);
    mdecLoadQuantTable(&mdecLumaQuantTable, 0x20U);
    mdecLoadQuantTable(&mdecChromaQuantTable, 0x20U);
    return quantTables;
}
