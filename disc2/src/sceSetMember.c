/* identical to func_80055C00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad0;
    unsigned char Idx;
    short Num;
} MEMBER_SET;

void setObjFieldByIndex(void *, unsigned int, int);

/**
 * SCE script command that sets a work-object member field by index. Reads the member index and 16-bit
 * value from the current script data, applies it via setObjFieldByIndex, then advances the script
 * pointer.
 */
int sceSetMember(SCE_TASK *pSce) {
    setObjFieldByIndex(pSce->pWork, (unsigned int) pSce->Data[1], (int) ((MEMBER_SET *) pSce->Data)->Num);
    pSce->Data += 4;
    return 1;
}
