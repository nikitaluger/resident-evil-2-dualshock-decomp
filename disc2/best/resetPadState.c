/* Partial candidate from function #25769804524 in project #6; rechecked locally. */
typedef struct {
    volatile s32 unk_0;
    volatile s32 unk_4;
} S80096460;

typedef struct {
    s32 unk_0;
    s32 unk_4;
} SB8;

extern volatile s32 D_800C3990;
extern s32 D_800C398C;
extern s32 (*D_800C395C)(s32);
extern S80096460 *D_800C39B8;
extern char D_800C4060[];
extern SB8 D_800C4070;
s32 func_8009575C(void);
s32 func_8009576C(void);
s32 func_8009580C(s32 arg0, s32 arg1);
s32 func_80096CCC(s32 arg0, void *arg1);
s32 func_80096CDC(s32 arg0, void *arg1);

void func_80096418(void) {
    void *p;
    S80096460 *ctrl;

    D_800C3990 = 0;
    func_8009575C();
    p = D_800C4060;
    func_80096CDC(2, p);
    func_80096CCC(2, p);
    ctrl = D_800C39B8;
    ctrl->unk_0 = -2;
    ctrl->unk_4 |= 1;
    func_8009580C(3, 0);
    func_8009576C();
    D_800C395C(D_800C398C);
    D_800C395C(D_800C398C + 0xF0);
    memset(&D_800C4070, 0, 8);
    D_800C3990 = 1;
}
