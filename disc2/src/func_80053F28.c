/* identical to func_80053F50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned short Logic_op;
    unsigned char Op;
} SCE_COND;

extern void (*D_800A7484[])();

unsigned int func_80053F28(SCE_TASK *pSce, unsigned char *pData, unsigned char Ofs) {
    unsigned short Logic_op;
    unsigned int Ret;
    unsigned int Cmd_ret;
    unsigned char *pEnd;

    pEnd = pData + Ofs;
    Ret = ((unsigned int (*)(SCE_TASK *)) D_800A7484[*pData])(pSce);
    pData = pSce->Data;
    while (pData != pEnd) {
        Logic_op = ((SCE_COND *) pData)->Logic_op;
        pData += 2;
        pSce->Data = pData;
        Cmd_ret = ((unsigned int (*)(SCE_TASK *)) D_800A7484[((SCE_COND *) (pData - 2))->Op])(pSce);
        pData = pSce->Data;
        if (Logic_op != 0) {
            Ret |= Cmd_ret;
        } else {
            Ret &= Cmd_ret;
        }
    }
    return Ret;
}
