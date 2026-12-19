/* identical to func_8003317C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern S75D8 D_800D7590;
extern S7670 D_800D7628;
extern u16 D_800D75DC;
extern u16 D_800D75DE;
extern u16 D_800D7592;
extern s16 D_800DFAA2;
extern u8 D_800CE598;
extern u16 D_800D41F0;

void func_80094A10(s32 arg0, u16 arg1);
s32 func_80094994(s32 arg0, u16 arg1);
s32 func_80094A30(s32 arg0);

void func_80033198(void) {
    S75D8 *p;
    S7670 *q;
    s16 mode;

    q = &D_800D7628;
    p = &D_800D7590;
    D_800D75DE = D_800D75DC;
    mode = D_800DFAA2;
    if (mode == 0) {
        s32 var_v0_a1;
        var_v0_a1 = D_800CE598 != 0;
        D_800D7590.f2 = -var_v0_a1 & 0xF0;
    } else {
        s32 var_v0_a2;
        var_v0_a2 = D_800CE598 == 0;
        D_800D7590.f2 = -var_v0_a2 & 0xF0;
    }
    p->f56 = 0;
    p->f2 = p->f2 + p->f50;
    func_80094994(q->f0[q->f11], D_800D41F0);
    func_80094A10(q->f8, p->f54);
    func_80094A30(0);
}
