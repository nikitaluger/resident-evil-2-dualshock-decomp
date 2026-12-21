/* identical to func_800545D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern short gSceWorkVar[];

void execArithOp(int, short *, int);

int func_800545B0(SCE_TASK *pSce) {
    int Op_no;
    int Dst_no;
    int Src_val;
    unsigned char *pData;

    pData = pSce->Data;
    Op_no = pData[1];
    Dst_no = pData[2];
    Src_val = gSceWorkVar[pData[3]];
    pSce->Data = pData + 4;
    execArithOp(Op_no, &gSceWorkVar[Dst_no], Src_val);
    return 1;
}
