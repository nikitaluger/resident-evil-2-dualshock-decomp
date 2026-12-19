/* identical to func_80018378 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct Mat8 {
    s32 w[8];
};

struct Local {
    s32 pre[8];
    struct Mat8 mat;
    s32 post[16];
};

struct Other {
    u8 pad0[0x6A];
    u16 f6A;
    u16 f6C;
};

struct Arg {
    u8 pad0[0x74];
    u16 f74[2];
    u8 pad78[0x120];
    struct Other *ptr198;
};

void func_8008E1AC(void *arg0, void *arg1);
void func_8002CEB0(s32 *arg0, s32 *arg1, s32 *arg2);
void func_80018728(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

void func_80018378(struct Arg *arg0) {
    struct Other *p;
    struct Other *q;
    void *t;
    s32 *pMat;
    s16 sum;
    struct Local loc;

    p = arg0->ptr198;
    t = (char *) arg0 + 0x24;
    func_8008E1AC((char *) arg0 + 0x74, t);
    pMat = loc.mat.w;
    q = p;
    p = (struct Other *) ((char *) p + 0x60C);
    func_8002CEB0(t, (s32 *) ((char *) q + 0x18), pMat);
    sum = arg0->f74[1] + q->f6A;
    q->f6C &= 0xFFF;
    func_80018728(p, pMat, 0x190, 0, 0x28, 4, 0, 0x190, 0, 0x18, 4, 0, sum);
}
