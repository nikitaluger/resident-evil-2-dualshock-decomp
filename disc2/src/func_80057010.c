/* identical to func_80057038 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x1CC];
    unsigned short Sce_flg;
} WORK;

int func_80057010(SCE_TASK *pSce) {
    unsigned char *pData;
    WORK *pEm;
    unsigned short Val;

    pData = pSce->Data;
    Val = *(unsigned short *) (pData + 2);
    if (pData[1] == 1) goto equal;
    if (pData[1] == 0) goto or;
    if (pData[1] == 2) goto xor;
    goto done;
or:
    pEm = (WORK *) pSce->pWork;
    pEm->Sce_flg |= Val;
    goto done;
equal:
    ((WORK *) pSce->pWork)->Sce_flg = Val;
    goto done;
xor:
    pEm = (WORK *) pSce->pWork;
    pEm->Sce_flg ^= Val;
done:
    pSce->Data += 4;
    return 1;
}
