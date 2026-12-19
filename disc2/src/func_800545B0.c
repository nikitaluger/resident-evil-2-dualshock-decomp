/* identical to func_800545D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern short D_800D47A4[];

void func_8005460C(int, short *, int);

int func_800545B0(SCE_TASK *pSce) {
    int Op_no;
    int Dst_no;
    int Src_val;
    unsigned char *pData;

    pData = pSce->Data;
    Op_no = pData[1];
    Dst_no = pData[2];
    Src_val = D_800D47A4[pData[3]];
    pSce->Data = pData + 4;
    func_8005460C(Op_no, &D_800D47A4[Dst_no], Src_val);
    return 1;
}
