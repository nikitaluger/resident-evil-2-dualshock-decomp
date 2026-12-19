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

extern ESP_WORK *D_800DCB88;

void func_80020950(void) {
    unsigned char *pAnm;

    D_800DCB88->r0 = 0;
    D_800DCB88->r1 = 0;
    D_800DCB88->pos_y36 = (short) D_800DCB88->pos14;
    D_800DCB88->anm_cnt21 = 0x1E;
    pAnm = D_800DCB88->pAnmseq;
    pAnm += D_800DCB88->anm_cnt21 * 8;
    D_800DCB88->anm20 = pAnm[2];
    D_800DCB88->be18 &= 0xFFFD;
}
