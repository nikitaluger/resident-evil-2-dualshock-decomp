typedef struct {
    volatile s32 unk_0;
    volatile s32 unk_4;
} S80096460;

typedef struct {
    s32 unk_0;
    s32 unk_4;
} SB8;

extern volatile s32 D_800C39D4;
extern s32 D_800C39D0;
extern s32 (*D_800C39A0)(s32);
extern S80096460 *D_800C39FC;
extern char D_800C40A8[];
extern SB8 D_800C40B8;
s32 func_800957A4(void);
s32 func_800957B4(void);
s32 func_80095854(s32 arg0, s32 arg1);
s32 func_80096D14(s32 arg0, void *arg1);
s32 func_80096D24(s32 arg0, void *arg1);

void func_80096460(void) {
    void *p;
    S80096460 *ctrl;

    D_800C39D4 = 0;
    func_800957A4();
    p = D_800C40A8;
    func_80096D24(2, p);
    func_80096D14(2, p);
    ctrl = D_800C39FC;
    ctrl->unk_0 = -2;
    ctrl->unk_4 |= 1;
    func_80095854(3, 0);
    func_800957B4();
    D_800C39A0(D_800C39D0);
    D_800C39A0(D_800C39D0 + 0xF0);
    memset(&D_800C40B8, 0, 8);
    D_800C39D4 = 1;
}
