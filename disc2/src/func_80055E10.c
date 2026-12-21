/* identical to func_80055E38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVar[];

int getWorkField(void *, unsigned int);

int func_80055E10(SCE_TASK *pSce) {
    unsigned int Dst_no;
    unsigned int Mem_no;
    signed char *pData;

    pData = (signed char *) pSce->Data;
    Dst_no = pData[1];
    Mem_no = pData[2];
    pSce->Data = (unsigned char *) (pData + 3);
    gSceWorkVar[Dst_no] = (short) getWorkField(pSce->pWork, Mem_no);
    return 1;
}
