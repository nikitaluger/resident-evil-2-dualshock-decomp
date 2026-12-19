/* identical to func_80039818 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFB34;

void func_800320FC(s32 arg0);
void func_8002C324(s32 arg0);
void func_8003AA10(void);
void func_8003B280(void);
void func_80031FB0(s32 arg0);
void func_80032128(s32 arg0);
void func_80032000(void);

void func_80039834(void) {
    s32 one;

    func_800320FC(0);
    func_8002C324(0);
    one = 1;
loop_1:
    {
        s32 v = D_800CFB34 & 3;
        if (v == 0) goto L80039860;
        if (v == one) goto L80039870;
        goto L80039888;
    L80039860:
        func_8003AA10();
        goto L80039878;
    L80039870:
        func_8003B280();
    L80039878:
        func_80031FB0(1);
        goto loop_1;
    L80039888:
        func_80032128(0);
        func_80032000();
        return;
    }
}
