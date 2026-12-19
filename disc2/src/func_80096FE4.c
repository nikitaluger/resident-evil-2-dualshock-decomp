/* identical to func_8009702C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[0x46];
    u8 unk46;
    u8 unk47;
    u8 unk48;
} S8009702C;

extern void func_800975CC(S8009702C *, u8);
extern void func_800975EC(S8009702C *, u8);
extern void func_8009760C(S8009702C *, u8);
extern void func_8009762C(S8009702C *);

void func_80096FE4(S8009702C *arg0) {
    switch (arg0->unk46) {
    case 2:
        func_800975CC(arg0, arg0->unk47);
        break;
    case 3:
        func_800975EC(arg0, arg0->unk47);
        break;
    case 4:
        if (arg0->unk48 == 0) {
            func_8009760C(arg0, arg0->unk47);
        } else {
            func_8009762C(arg0);
        }
        break;
    }
}
