void TransposeMatrix(void *, void *);
void MulMatrix0(void *, void *, void *);
void func_8008D7D4(void *, s32 *, s32 *);

void func_8002D030(void *arg0, void *arg1, void *arg2) {
    s32 sp10[8];
    s32 sp30[3];

    TransposeMatrix(arg0, sp10);
    MulMatrix0(sp10, arg1, arg2);
    sp30[0] = ((s32 *)arg1)[5] - ((s32 *)arg0)[5];
    sp30[1] = ((s32 *)arg1)[6] - ((s32 *)arg0)[6];
    sp30[2] = ((s32 *)arg1)[7] - ((s32 *)arg0)[7];
    func_8008D7D4(sp10, sp30, sp30);
    ((s32 *)arg2)[5] = sp30[0];
    ((s32 *)arg2)[6] = sp30[1];
    ((s32 *)arg2)[7] = sp30[2];
}
