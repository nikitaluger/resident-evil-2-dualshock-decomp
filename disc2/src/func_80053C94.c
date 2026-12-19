/* identical to func_80053CBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

int func_80053C94(SCE_TASK *pSce) {
    unsigned int Sub_idx;
    unsigned int Loop_idx;

    Sub_idx = pSce->Sub_ctr;
    Loop_idx = pSce->Loop_ctr[Sub_idx];
    if (--pSce->Lcnt[Sub_idx][Loop_idx]) {
        pSce->Data = pSce->Lstack[Sub_idx][Loop_idx];
    } else {
        pSce->Data += 2;
        pSce->Loop_ctr[Sub_idx]--;
    }
    return 1;
}
