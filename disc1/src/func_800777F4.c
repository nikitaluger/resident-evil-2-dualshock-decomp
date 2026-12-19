struct MEMORY_MANAGE {
    void *pAddress;
    u32 Size;
};
extern struct MEMORY_MANAGE D_800D5BA0[];
extern struct MEMORY_MANAGE *D_800AB204;

s32 func_800777F4(void **p) {
    register struct MEMORY_MANAGE *pMem;
    s32 isBefore;
    s32 Ret;

    pMem = D_800D5BA0;
    while ((pMem->pAddress != *p) && (pMem != &D_800D5BA0[8])) {
        pMem++;
    }
    if (pMem == &D_800D5BA0[8]) {
        Ret = 1;
    } else {
        *p = NULL;
        isBefore = (pMem < D_800AB204);
        pMem->pAddress = NULL;
        if (isBefore) {
            D_800AB204 = pMem;
        }
        Ret = 0;
    }
    return Ret;
}
