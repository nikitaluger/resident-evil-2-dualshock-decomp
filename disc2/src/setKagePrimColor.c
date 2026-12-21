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

void setKagePrimColor(unsigned int *pK, unsigned int Color) {
    KAGE_WORK *pPrim;
    unsigned char cnt;

    cnt = 9;
    pPrim = (KAGE_WORK *) pK[6];
    do {
        cnt = cnt - 1;
        *(unsigned int *) &pPrim->Prim[0].r0 = (*(unsigned int *) &pPrim->Prim[0].r0 & 0xFF000000) | Color;
        *(unsigned int *) &pPrim->Prim[1].r0 = (*(unsigned int *) &pPrim->Prim[1].r0 & 0xFF000000) | Color;
        pPrim++;
    } while (cnt != 0);
}
