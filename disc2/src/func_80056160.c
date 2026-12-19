/* identical to func_80056188 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8005460C(int, short *, int);
short *func_8005623C(void *, unsigned int);

int func_80056160(SCE_TASK *pSce) {
    int Imm;
    unsigned short Cmd_word;
    short *Ans;

    Cmd_word = ((MEMBER_CALC *) pSce->Data)->Operator_Member;
    Imm = ((MEMBER_CALC *) pSce->Data)->Num;
    Ans = func_8005623C(pSce->pWork, (unsigned int) (Cmd_word >> 8));
    func_8005460C(Cmd_word & 0xFF, Ans, (int) Imm);
    pSce->Data += 6;
    return 1;
}
