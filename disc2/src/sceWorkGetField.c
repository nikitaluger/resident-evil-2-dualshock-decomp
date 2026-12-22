/* identical to func_80055E38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVar[];

int getWorkField(void *, unsigned int);

/**
 * SCE script command: reads a 3-byte operand (destination variable, work field) from the task's
 * bytecode stream, stores the selected work field into gSceWorkVar and advances the stream. Returns 1
 * so the task keeps running.
 */
int sceWorkGetField(SCE_TASK *pSce) {
    unsigned int varNo;
    unsigned int fieldNo;
    signed char *pCode;

    pCode = (signed char *) pSce->Data;
    varNo = pCode[1];
    fieldNo = pCode[2];
    pSce->Data = (unsigned char *) (pCode + 3);
    gSceWorkVar[varNo] = (short) getWorkField(pSce->pWork, fieldNo);
    return 1;
}
