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

extern ESP_WORK *gEspCurrent;

void func_80020950(void) {
    unsigned char *pAnm;

    gEspCurrent->r0 = 0;
    gEspCurrent->r1 = 0;
    gEspCurrent->pos_y36 = (short) gEspCurrent->pos14;
    gEspCurrent->anm_cnt21 = 0x1E;
    pAnm = gEspCurrent->pAnmseq;
    pAnm += gEspCurrent->anm_cnt21 * 8;
    gEspCurrent->anm20 = pAnm[2];
    gEspCurrent->be18 &= 0xFFFD;
}
