typedef struct {
    u8 pad0[0x46];
    u8 unk46;
    u8 unk47;
    u8 unk48;
} S8009702C;

extern void func_80097614(S8009702C *, u8);
extern void func_80097634(S8009702C *, u8);
extern void func_80097654(S8009702C *, u8);
extern void func_80097674(S8009702C *);

void func_8009702C(S8009702C *arg0) {
    switch (arg0->unk46) {
    case 2:
        func_80097614(arg0, arg0->unk47);
        break;
    case 3:
        func_80097634(arg0, arg0->unk47);
        break;
    case 4:
        if (arg0->unk48 == 0) {
            func_80097654(arg0, arg0->unk47);
        } else {
            func_80097674(arg0);
        }
        break;
    }
}
