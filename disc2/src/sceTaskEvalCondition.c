/* identical to func_80055E8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Evaluates an SCE task script condition: reads a 2-byte field id and 4-byte
 * compare value from the task data, advances the data pointer by 6, fetches
 * the work field, and compares it with one of 7 operators (==, < unsigned,
 * > signed, < signed, >= signed, !=, &). Returns non-zero when true. */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

int getWorkField(void *, unsigned int);

int sceTaskEvalCondition(SCE_TASK *pSce) {
    int Cmp_word;
    unsigned char *pData;
    unsigned int Mem_val;
    unsigned int Ret;
    int Cmp_op;
    unsigned int Cmp_val;

    pData = pSce->Data;
    Cmp_word = *(unsigned short *) (pData + 2);
    Cmp_val = (unsigned int) *(short *) (pData + 4);
    pSce->Data = pData + 6;
    do { Mem_val = getWorkField(pSce->pWork, Cmp_word & 0xFF); } while (0);
    Cmp_op = Cmp_word >> 8;
    Ret = (unsigned int) ((unsigned int) Cmp_op < 7);
    if (Ret != 0) {
        switch (Cmp_op) {
        case 0: return (unsigned int) (Mem_val == Cmp_val);
        case 1: return (unsigned int) ((int) Cmp_val < (int) Mem_val);
        case 2: return ((int) Mem_val < (int) Cmp_val) ^ 1;
        case 3: return (unsigned int) ((int) Mem_val < (int) Cmp_val);
        case 4: return ((int) Cmp_val < (int) Mem_val) ^ 1;
        case 5: return (unsigned int) (Mem_val != Cmp_val);
        case 6: Ret = (unsigned int) ((Mem_val & Cmp_val) != 0); break;
        }
    }
    return Ret;
}
