typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

int getWorkField(void *, unsigned int);

int func_80055E8C(SCE_TASK *pSce) {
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
