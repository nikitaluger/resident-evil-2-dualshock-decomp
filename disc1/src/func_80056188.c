typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[2];
    unsigned short Operator_Member;
    short Num;
} MEMBER_CALC;

void func_80054634(int, short *, int);
short *getEnemyWorkMember(void *, unsigned int);

int func_80056188(SCE_TASK *pSce) {
    int Imm;
    unsigned short Cmd_word;
    short *Ans;

    Cmd_word = ((MEMBER_CALC *) pSce->Data)->Operator_Member;
    Imm = ((MEMBER_CALC *) pSce->Data)->Num;
    Ans = getEnemyWorkMember(pSce->pWork, (unsigned int) (Cmd_word >> 8));
    func_80054634(Cmd_word & 0xFF, Ans, (int) Imm);
    pSce->Data += 6;
    return 1;
}
