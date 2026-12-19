/* identical to func_8002D030 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008E16C(void *, void *);
void func_8008D67C(void *, void *, void *);
void func_8008D78C(void *, s32 *, s32 *);

void func_8002D04C(void *arg0, void *arg1, void *arg2) {
    s32 sp10[8];
    s32 sp30[3];

    func_8008E16C(arg0, sp10);
    func_8008D67C(sp10, arg1, arg2);
    sp30[0] = ((s32 *)arg1)[5] - ((s32 *)arg0)[5];
    sp30[1] = ((s32 *)arg1)[6] - ((s32 *)arg0)[6];
    sp30[2] = ((s32 *)arg1)[7] - ((s32 *)arg0)[7];
    func_8008D78C(sp10, sp30, sp30);
    ((s32 *)arg2)[5] = sp30[0];
    ((s32 *)arg2)[6] = sp30[1];
    ((s32 *)arg2)[7] = sp30[2];
}
