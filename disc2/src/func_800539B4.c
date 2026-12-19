/* identical to func_800539DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad0[2];
    signed char Sub_ctr;
    unsigned char pad3[5];
    signed char Loop_ctr[4];
    unsigned char padC[0x10];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char pad60[0x40];
    short Lcnt[4][4];
} SCE_TASK;

int func_800539B4(SCE_TASK *pSce) {
    int Sub_idx;
    unsigned char Loop_cnt;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_idx = (signed char) pSce->Sub_ctr;
    pSce->Data = pData + 1;
    Loop_cnt = pSce->Loop_ctr[Sub_idx] + 1;
    pSce->Loop_ctr[Sub_idx] = Loop_cnt;
    pSce->Lcnt[Sub_idx][(signed char) Loop_cnt] = *(short *) (pData + 2);
    return 1;
}
