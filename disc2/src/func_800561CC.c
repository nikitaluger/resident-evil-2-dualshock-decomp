/* identical to func_800561F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short D_800D47A4[];

short *func_8005623C(void *, unsigned int);
void func_8005460C(int, short *, int);

int func_800561CC(SCE_TASK *pSce) {
    short *Ans;

    Ans = func_8005623C(pSce->pWork, (unsigned int) pSce->Data[2]);
    func_8005460C((unsigned int) pSce->Data[1], Ans, (int) D_800D47A4[pSce->Data[3]]);
    pSce->Data += 4;
    return 1;
}
