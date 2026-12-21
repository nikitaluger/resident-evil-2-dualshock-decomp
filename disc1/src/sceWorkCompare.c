typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

int getWorkField(void *, unsigned int);

/**
 * Reads a work-field comparison command from the SCE data stream and evaluates
 * it against the task work field. Returns nonzero when the comparison passes.
 */
int sceWorkCompare(SCE_TASK *pSce) {
    int cmpWord;
    unsigned char *pData;
    unsigned int memValue;
    unsigned int result;
    int cmpOp;
    unsigned int cmpValue;

    pData = pSce->Data;
    cmpWord = *(unsigned short *) (pData + 2);
    cmpValue = (unsigned int) *(short *) (pData + 4);
    pSce->Data = pData + 6;
    do { memValue = getWorkField(pSce->pWork, cmpWord & 0xFF); } while (0);
    cmpOp = cmpWord >> 8;
    result = (unsigned int) ((unsigned int) cmpOp < 7);
    if (result != 0) {
        switch (cmpOp) {
        case 0: return (unsigned int) (memValue == cmpValue);
        case 1: return (unsigned int) ((int) cmpValue < (int) memValue);
        case 2: return ((int) memValue < (int) cmpValue) ^ 1;
        case 3: return (unsigned int) ((int) memValue < (int) cmpValue);
        case 4: return ((int) cmpValue < (int) memValue) ^ 1;
        case 5: return (unsigned int) (memValue != cmpValue);
        case 6: result = (unsigned int) ((memValue & cmpValue) != 0); break;
        }
    }
    return result;
}
