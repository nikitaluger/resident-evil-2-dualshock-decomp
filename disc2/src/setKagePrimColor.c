/* identical to setKagePrimColor in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned int r0;
    unsigned char pad2[8];
} POLY;

typedef struct {
    POLY Prim[2];
    unsigned char tail[0x68 - 0x50];
} KAGE_WORK;

/**
 * Sets the RGB color on all 9 shadow (kage) primitive pairs in a kage work object, preserving each
 * primitive's GPU code byte.
 */
void setKagePrimColor(unsigned int *kageWork, unsigned int color) {
    KAGE_WORK *prim;
    unsigned char count;

    count = 9;
    prim = (KAGE_WORK *) kageWork[6];
    do {
        count = count - 1;
        *(unsigned int *) &prim->Prim[0].r0 = (*(unsigned int *) &prim->Prim[0].r0 & 0xFF000000) | color;
        *(unsigned int *) &prim->Prim[1].r0 = (*(unsigned int *) &prim->Prim[1].r0 & 0xFF000000) | color;
        prim++;
    } while (count != 0);
}
