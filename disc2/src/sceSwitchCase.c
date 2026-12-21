/* identical to func_80054020 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Status;
    signed char Sub_ctr;
    unsigned char Task_level;
    signed char Ifel_ctr[4];
    signed char Loop_ctr[4];
    signed char Loop_if_class[4][4];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char *Lbreak[4][4];
    short Lcnt[4][4];
    unsigned int Stack[4][8];
    unsigned int *pS_SP;
    unsigned char *Ret_addr[4];
} SCE_TASK;

extern short gSceWorkVar[];

/**
 * Executes the SCE script switch/case opcode, matching a work-variable value against case entries and
 * jumping to the selected branch or break/default.
 */
int sceSwitchCase(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int D1;
    int D2;
    unsigned int Work_no;
    unsigned int Sub_ctr;
    unsigned int Loop_ctr;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Work_no = pData[1];
    D0 = *(unsigned short *) (pData + 2);
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    pData += 4;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    D2 = gSceWorkVar[Work_no];
    while (1) {
        if ((D1 = *pData) == 21) {
            pData += 2;
            break;
        }
        if (D1 == 22) {
            pSce->Loop_ctr[Sub_ctr]--;
            pData += 2;
            break;
        }
        D0 = *(unsigned short *) (pData + 2);
        D1 = *(short *) (pData + 4);
        pData += 6;
        if (D2 == D1) {
            break;
        }
        pData += D0;
    }
    pSce->Data = pData;
    return 1;
}
