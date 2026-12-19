/* identical to func_80053A24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

int func_800539FC(SCE_TASK *pSce) {
    unsigned int Sub_ctr;

    Sub_ctr = pSce->Sub_ctr;
    if (--pSce->Lcnt[Sub_ctr][pSce->Loop_ctr[Sub_ctr]] == 0) {
        pSce->Data += 3;
        pSce->Loop_ctr[Sub_ctr]--;
    }
    return 2;
}
