typedef struct SceTask {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SceTask;

typedef struct SceWork {
    unsigned char pad[0x1CC];
    unsigned short Sce_flg;
} SceWork;

/* SCE flag command: depending on the command byte at Data[1] (0 = OR, 1 = set,
 * 2 = XOR), applies the 16-bit value at Data+2 to the work's Sce_flg, then
 * advances Data by 4. Returns 1. */
int sceExecFlagCommand(SceTask *pSce) {
    unsigned char *pData;
    SceWork *pEm;
    unsigned short val;

    pData = pSce->Data;
    val = *(unsigned short *)(pData + 2);
    if (pData[1] == 1) goto equal;
    if (pData[1] == 0) goto or;
    if (pData[1] == 2) goto xor;
    goto done;
or:
    pEm = (SceWork *)pSce->pWork;
    pEm->Sce_flg |= val;
    goto done;
equal:
    ((SceWork *)pSce->pWork)->Sce_flg = val;
    goto done;
xor:
    pEm = (SceWork *)pSce->pWork;
    pEm->Sce_flg ^= val;
done:
    pSce->Data += 4;
    return 1;
}
