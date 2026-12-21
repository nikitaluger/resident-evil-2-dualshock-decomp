typedef struct {
    unsigned int Off_x;
    unsigned int Half_x;
    unsigned char pad8[6];
    unsigned char Be_flg;
    unsigned char padF[5];
    void *pPos;
    unsigned char pad18[4];
    unsigned int prim0_r0;
    unsigned char pad20[0x24];
    unsigned int prim1_r0;
    unsigned char pad48[0x20];
} KAGE_WORK;

extern KAGE_WORK gKageWork[];

/**
 * Finds a free shadow (kage) work slot and initializes it with position, size, and color.
 * Stores the slot pointer in *pKage, or 0 if no free slot is available.
 */
void setKageWork(unsigned int *pKage, unsigned int offX, unsigned int halfX, unsigned int color, void *pPos) {
    KAGE_WORK *pWork;
    int slotsLeft;

    pWork = gKageWork;
    slotsLeft = 0x32;
    while (pWork->Be_flg != 0) {
        slotsLeft--;
        if (slotsLeft == 0) {
            break;
        }
        pWork++;
    }
    if (slotsLeft == 0) {
        *pKage = 0;
    } else {
        *pKage = (unsigned int) pWork;
        pWork->Be_flg = 5;
        pWork->pPos = pPos;
        if (color != 0) {
            pWork->prim0_r0 = (pWork->prim0_r0 & 0xFF000000) | color;
            pWork->prim1_r0 = (pWork->prim1_r0 & 0xFF000000) | color;
        } else {
            pWork->prim0_r0 = (pWork->prim0_r0 & 0xFF000000) | 0x808080;
            pWork->prim1_r0 = (pWork->prim1_r0 & 0xFF000000) | 0x808080;
        }
        *(unsigned int *) &pWork->Off_x = offX;
        *(unsigned int *) &pWork->Half_x = halfX;
    }
}
