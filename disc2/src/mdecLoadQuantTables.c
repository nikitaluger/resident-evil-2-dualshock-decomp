/* identical to func_80094934 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void mdecDmaSend(s32 *, u32);
extern s32 g_mdecWork0;
extern s32 g_mdecQuantTableY;
extern s32 g_mdecQuantTableC;
extern s32 g_mdecWork1;

/**
 * Loads two 16-word MDEC quantization tables from source into the MDEC work buffers,
 * DMA-sends both buffers to the MDEC, and returns the source pointer.
 */
s32 *mdecLoadQuantTables(s32 *table) {
    s32 *src = table;
    s32 *dst = &g_mdecQuantTableY;
    s32 count = 0xF;
    s32 word;

    do {
        word = *src;
        src += 1;
        count -= 1;
        *dst = word;
        dst += 1;
    } while (count != -1);
    dst = &g_mdecQuantTableC;
    src = table + 0x10;
    count = 0xF;
    do {
        word = *src;
        src += 1;
        count -= 1;
        *dst = word;
        dst += 1;
    } while (count != -1);
    mdecDmaSend(&g_mdecWork0, 0x20U);
    mdecDmaSend(&g_mdecWork1, 0x20U);
    return table;
}
