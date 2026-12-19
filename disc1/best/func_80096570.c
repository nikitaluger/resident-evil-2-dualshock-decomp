typedef struct S9684CSio {
    vu8 data;
    u8 pad01[3];
    vu16 stat;
    u8 pad06[2];
    vu16 f08;
    vu16 ctrl;
    u8 pad0C[2];
    vu16 f0E;
} S9684CSio;

typedef struct S9684CArg0_96570 {
    u8 pad00[0xC];
    s32 f0C;
    u8 pad10[0x26];
    u8 f36;
    u8 pad37[5];
    u8 *f3C;
    u8 pad40[0x10];
    u8 f50;
    u8 pad51[0x97];
    u8 fE8;
} S9684CArg0_96570;

extern S9684CSio *D_800C3A00;
extern volatile s32 *D_800C39FC;
extern s32 D_800C39DC;
extern s32 D_800C39F4[];
extern s32 (*D_800C39BC)(void *);
extern s32 (*D_800C39C0)(void *);

s32 func_80096CE8(void);
s32 func_80098754(s32 arg0);

s32 func_80096570(S9684CArg0_96570 *arg0) {
    D_800C3A00->ctrl = 0x40;
    D_800C3A00->ctrl = 0;
    D_800C3A00->f08 = 0xD;
    D_800C3A00->f0E = 0x88;
    func_80098754(arg0->fE8 == 8 ? 0x50 : 0x91);
    D_800C3A00->ctrl = D_800C39DC != 0 ? 0x3003 : 0x1003;
    if (D_800C39F4[D_800C39DC] >= 0) {
        while (D_800C39F4[D_800C39DC] > 0) {
            D_800C39F4[D_800C39DC]--;
            D_800C39BC((void *)(arg0->f0C + D_800C39F4[D_800C39DC] * 0xF0));
        }
        if (D_800C39F4[D_800C39DC] == 0) {
            D_800C39F4[D_800C39DC] = -1;
            ((s32 (*)(void *, s32 *))D_800C39BC)(arg0, &D_800C39F4[D_800C39DC]);
            D_800C39C0(arg0);
        }
    }
    if (D_800C3A00->stat & 0x200) {
        D_800C3A00->ctrl |= 0x10;
        if (D_800C3A00->stat & 0x200) {
            D_800C3A00->data = 1;
            func_80096CE8();
            D_800C3A00->data;
            return 0;
        }
        *D_800C39FC = -0x81;
    }
    if (arg0->f50 == 0 || arg0->f36 == 0) {
        *arg0->f3C = 0;
        return 1;
    }
    return 0;
}
