typedef struct {
    unsigned char pad[0x1C];
    unsigned int r0;
    unsigned char pad2[8];
} POLY;

typedef struct {
    POLY Prim[2];
    unsigned char tail[0x68 - 0x50];
} KAGE_WORK;

/* Sets the color (keeping the alpha/top byte) on two shadow POLY primitives per KAGE_WORK entry, iterating 9 entries forward from the work pointer stored at kagePtr[6]. */ void kageSetColor(unsigned int *kagePtr, unsigned int color) {
    KAGE_WORK *work;
    unsigned char count;

    count = 9;
    work = (KAGE_WORK *) kagePtr[6];
    do {
        count = count - 1;
        *(unsigned int *) &work->Prim[0].r0 = (*(unsigned int *) &work->Prim[0].r0 & 0xFF000000) | color;
        *(unsigned int *) &work->Prim[1].r0 = (*(unsigned int *) &work->Prim[1].r0 & 0xFF000000) | color;
        work++;
    } while (count != 0);
}
