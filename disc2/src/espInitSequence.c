/* identical to func_80020950 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char r0;
    unsigned char r1;
    unsigned char pad2[0x12];
    int pos14;
    unsigned short be18;
    unsigned char pad1A[6];
    unsigned char anm20;
    unsigned char anm_cnt21;
    unsigned char pad22[0x14];
    short pos_y36;
    unsigned char pad38[0x38];
    unsigned char *pAnmseq;
} ESP_WORK;

extern ESP_WORK *gEspWork;

/**
 * Initialises one ESP effect work entry: clears r0/r1, copies pos14 into pos_y36,
 * sets the animation counter to 30, reads animation-sequence byte [2] at the
 * counter offset into anm20, and clears bit 1 of be18.
 */
void espInitSequence(void) {
    unsigned char *pAnm;

    gEspWork->r0 = 0;
    gEspWork->r1 = 0;
    gEspWork->pos_y36 = (short) gEspWork->pos14;
    gEspWork->anm_cnt21 = 0x1E;
    pAnm = gEspWork->pAnmseq;
    pAnm += gEspWork->anm_cnt21 * 8;
    gEspWork->anm20 = pAnm[2];
    gEspWork->be18 &= 0xFFFD;
}
