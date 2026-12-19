typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern short D_800D47EC[];

void func_80054634(int, short *, int);

int func_800545D8(SCE_TASK *pSce) {
    int Op_no;
    int Dst_no;
    int Src_val;
    unsigned char *pData;

    pData = pSce->Data;
    Op_no = pData[1];
    Dst_no = pData[2];
    Src_val = D_800D47EC[pData[3]];
    pSce->Data = pData + 4;
    func_80054634(Op_no, &D_800D47EC[Dst_no], Src_val);
    return 1;
}
