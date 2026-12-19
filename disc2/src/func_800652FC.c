/* identical to func_80065324 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct Big20 {
    u8 pad[0x20];
};

struct Vec3 {
    s16 x;
    s16 y;
    s16 z;
};

struct Out {
    u16 x;
    u16 pad2;
    u16 y;
    u16 pad6;
};

struct Obj {
    u8 pad0[0x38];
    s32 f38;
    u8 pad3C[4];
    s32 f40;
};

extern struct Obj *D_800CE2E8;
extern s32 D_800CFBE8;
extern s32 D_800CFBF0;
extern u16 D_800CFC26;

void func_8008E1AC(struct Vec3 *arg0, struct Big20 *arg1);
void func_8008DB5C(struct Big20 *arg0, struct Vec3 *arg1, struct Out *arg2);
u32 func_8008D2AC(s32 arg0, struct Obj *arg1, s32 arg2);

u32 func_800652FC(s16 arg0, s32 arg1, s32 arg2, void *arg3) {
    struct Big20 big;
    struct Vec3 v30;
    struct Vec3 v38;
    struct Out out1;
    struct Out out2;
    s32 dx;
    s32 dy;
    u32 result;
    u32 result2;

    v30.z = 0;
    v30.x = 0;
    v30.y = D_800CFC26 + arg1;
    func_8008E1AC(&v30, &big);
    v38.x = arg0;
    v38.z = 0;
    v38.y = 0;
    func_8008DB5C(&big, &v38, &out1);
    dx = (s16) (D_800CE2E8->f38 - (out1.x + D_800CFBE8));
    dy = (s16) (D_800CE2E8->f40 - (out1.y + D_800CFBF0));
    result = func_8008D2AC(dx * dx + dy * dy, D_800CE2E8, dx * dx);
    v30.y = D_800CFC26 + arg2;
    func_8008E1AC(&v30, &big);
    func_8008DB5C(&big, &v38, &out2);
    dx = (s16) (D_800CE2E8->f38 - (out2.x + D_800CFBE8));
    dy = (s16) (D_800CE2E8->f40 - (out2.y + D_800CFBF0));
    result2 = func_8008D2AC(dx * dx + dy * dy, D_800CE2E8, dx * dx);
    *(s16 *) arg3 = out1.x + D_800CFBE8;
    *(s16 *) ((s8 *) arg3 + 4) = out1.y + D_800CFBF0;
    if (result2 < result) {
        *(s16 *) arg3 = out2.x + D_800CFBE8;
        result = result2;
        *(s16 *) ((s8 *) arg3 + 4) = out2.y + D_800CFBF0;
    }
    return result;
}
