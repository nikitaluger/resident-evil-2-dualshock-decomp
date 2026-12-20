typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned short Logic_op;
    unsigned char Op;
} SCE_COND;

extern void (*gSceneOpcodeTbl[])();

unsigned int func_80053F50(SCE_TASK *pSce, unsigned char *pData, unsigned char Ofs) {
    unsigned short Logic_op;
    unsigned int Ret;
    unsigned int Cmd_ret;
    unsigned char *pEnd;

    pEnd = pData + Ofs;
    Ret = ((unsigned int (*)(SCE_TASK *)) gSceneOpcodeTbl[*pData])(pSce);
    pData = pSce->Data;
    while (pData != pEnd) {
        Logic_op = ((SCE_COND *) pData)->Logic_op;
        pData += 2;
        pSce->Data = pData;
        Cmd_ret = ((unsigned int (*)(SCE_TASK *)) gSceneOpcodeTbl[((SCE_COND *) (pData - 2))->Op])(pSce);
        pData = pSce->Data;
        if (Logic_op != 0) {
            Ret |= Cmd_ret;
        } else {
            Ret &= Cmd_ret;
        }
    }
    return Ret;
}
