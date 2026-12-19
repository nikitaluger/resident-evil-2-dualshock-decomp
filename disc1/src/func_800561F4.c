typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short D_800D47EC[];

short *getEnemyWorkMember(void *, unsigned int);
void func_80054634(int, short *, int);

int func_800561F4(SCE_TASK *pSce) {
    short *Ans;

    Ans = getEnemyWorkMember(pSce->pWork, (unsigned int) pSce->Data[2]);
    func_80054634((unsigned int) pSce->Data[1], Ans, (int) D_800D47EC[pSce->Data[3]]);
    pSce->Data += 4;
    return 1;
}
