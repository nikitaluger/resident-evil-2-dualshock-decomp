extern u8 g_ecgPrimU[];
extern u8 g_ecgPrimV[];
extern u8 g_ecgPrimW[];
extern u8 g_ecgPrimH[];
extern u8 g_statusScreenWork[];

s32 computeClut(s32, s32);

/**
 * Initialises the ECG (condition) sprite primitives used by the status screen.
 *
 * Four 0x14-byte textured sprites at 0x80198100 are filled from the ECG
 * attribute table (UV, CLUT and size) and 64 short entries at 0x80198180 get
 * the default colour/attribute.  Finally the ECG window position is stored in
 * g_statusScreenWork.
 */
void initEcgPrims(void) {
    StatusSprt *sprt;
    StatusCell8 *cell;
    u8 *status;
    s32 clut;
    s32 uvOfs;
    s32 pair;
    s32 count;
    s32 code;
    s32 attr;
    s32 color;

    sprt = (StatusSprt *)0x80198100;
    cell = (StatusCell8 *)0x80198180;
    status = g_statusScreenWork;
    clut = computeClut(0, 0x1E4) & 0xFFFF;
    code = 4;
    attr = 0x66;
    color = 0x80;
    uvOfs = 8;
    do {
        uvOfs -= 4;
        for (pair = 2; pair != 0; pair--) {
            sprt->code = code;
            sprt->attr07 = attr;
            sprt->r = color;
            sprt->g = color;
            sprt->b = color;
            sprt->u = g_ecgPrimU[uvOfs];
            sprt->v = g_ecgPrimV[uvOfs];
            sprt->w = g_ecgPrimW[uvOfs];
            sprt->h = g_ecgPrimH[uvOfs];
            sprt->clut = clut;
            sprt++;
        }
    } while (uvOfs != 0);
    for (count = 0x40; count != 0; count--) {
        cell->code = 3;
        cell->attr07 = 0x42;
        cell->r = 0x80;
        cell->g = 0x80;
        cell->b = 0x80;
        cell++;
    }
    *(s16 *)(status + 0x64) = 0xA;
    *(s16 *)(status + 0x66) = 0x46;
    *(s16 *)(status + 0x3C) = 0x3A;
    *(s16 *)(status + 0x60) = 0;
    *(status + 0x63) = 0;
    *(status + 0x62) = 0;
    *(s16 *)(status + 0x3E) = 0x1D;
}
