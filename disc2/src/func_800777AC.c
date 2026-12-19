/* identical to func_800777F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MEMORY_MANAGE {
    void *pAddress;
    u32 Size;
};
extern struct MEMORY_MANAGE D_800D5B58[];
extern struct MEMORY_MANAGE *D_800AB1C0;

s32 func_800777AC(void **p) {
    register struct MEMORY_MANAGE *pMem;
    s32 isBefore;
    s32 Ret;

    pMem = D_800D5B58;
    while ((pMem->pAddress != *p) && (pMem != &D_800D5B58[8])) {
        pMem++;
    }
    if (pMem == &D_800D5B58[8]) {
        Ret = 1;
    } else {
        *p = NULL;
        isBefore = (pMem < D_800AB1C0);
        pMem->pAddress = NULL;
        if (isBefore) {
            D_800AB1C0 = pMem;
        }
        Ret = 0;
    }
    return Ret;
}
