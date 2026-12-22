/* identical to func_80055C50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVar[];

void setObjFieldByIndex(void *, unsigned int, int);

/**
 * Sets an object-work field selected by script data to the value of a script work variable.
 */
int sceSetObjFieldFromWork(SCE_TASK *pSce) {
    setObjFieldByIndex(pSce->pWork, (unsigned int) pSce->Data[1], (int) gSceWorkVar[pSce->Data[2]]);
    pSce->Data += 3;
    return 1;
}
