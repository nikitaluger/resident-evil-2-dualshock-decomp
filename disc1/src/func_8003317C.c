typedef struct {
    u8 pad00[2];
    u16 f2;
    u8 pad04[0x48];
    u16 f4C;
    u16 f4E;
    u16 f50;
    u8 pad52[2];
    u16 f54;
    u16 f56;
} S75D8;

typedef struct {
    s32 f0[2];
    s32 f8;
    u8 pad0C[5];
    u8 f11;
} S7670;

extern S75D8 gVmDisp;
extern S7670 gVmWork;
extern u16 D_800D7624;
extern u16 D_800D7626;
extern u16 D_800D75DA;
extern s16 D_800DFAEA;
extern u8 gCbufId;
extern u16 gMovieIsrgb24;

void func_80094A58(s32 arg0, u16 arg1);
s32 func_800949DC(s32 arg0, u16 arg1);
s32 func_80094A78(s32 arg0);

void func_8003317C(void) {
    S75D8 *p;
    S7670 *q;
    s16 mode;

    q = &gVmWork;
    p = &gVmDisp;
    D_800D7626 = D_800D7624;
    mode = D_800DFAEA;
    if (mode == 0) {
        s32 var_v0_a1;
        var_v0_a1 = gCbufId != 0;
        gVmDisp.f2 = -var_v0_a1 & 0xF0;
    } else {
        s32 var_v0_a2;
        var_v0_a2 = gCbufId == 0;
        gVmDisp.f2 = -var_v0_a2 & 0xF0;
    }
    p->f56 = 0;
    p->f2 = p->f2 + p->f50;
    func_800949DC(q->f0[q->f11], gMovieIsrgb24);
    func_80094A58(q->f8, p->f54);
    func_80094A78(0);
}
