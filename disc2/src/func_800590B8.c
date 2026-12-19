typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char Cc_ctr;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    unsigned char pad8[0x30];
    short Cc_dr_rect[2][4];
    void *pOm;
} CC_PARTS_WORK;

typedef struct {
    CC_PARTS_WORK Cc_parts[30];
    unsigned char pad[2];
    unsigned char Ccol_no;
    unsigned char Ctex_old;
} CC_WORK;

extern CC_WORK D_800D6C00;
#define D_800D6C48 D_800D6C00

int func_800590B8(SCE_TASK *pSce) {
    CC_PARTS_WORK *pCcp;
    unsigned int D0;
    unsigned int i;
    unsigned char *pData;

    D0 = D_800D6C48.Ccol_no;
    for (i = 0; i < D0; i++) {
        pCcp = &D_800D6C48.Cc_parts[i];
        if ((void *) pCcp->pOm == pSce->pWork) goto step;
    }
    goto end;
step:
    pData = pSce->Data;
    pCcp->Cc_ctr = pData[1] | (pCcp->Cc_ctr & 0xC0);
    pCcp->Cc_cnt = pData[2];
    pCcp->Cc_wait = pData[3];
    pCcp->Cc_num = pData[4];
end:
    pSce->Data += 5;
    return 1;
}
