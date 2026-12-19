/* identical to func_80195940 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CE598;
extern u8 D_80196AB4[];
extern s16 D_8019702E[];
extern s32 D_800CC1E0;

void func_8008F8D0(s32 arg0, void *arg1);
void func_80091264(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_80195958(void) {
    u8 *base;
    s32 idx;
    u8 *q;
    u8 *p;
    s16 *s1;
    u8 col;
    u8 *temp;

    base = D_80196AB4;
    idx = D_800CE598;
    temp = base + 0x20;
    q = temp;
    s1 = D_8019702E;
    col = *(u8 *)s1;
    idx *= 0x10;
    q += idx;
    p = base + idx;

    q[4] = col;
    q[5] = col;
    q[6] = col;
    p[4] = col;
    p[5] = col;
    p[6] = col;

    if (s1[0] > 0) {
        u8 *r;

        func_8008F8D0(D_800CC1E0 + 0x10, p);
        func_8008F8D0(D_800CC1E0 + 0x10, q);
        r = (u8 *)s1 + 0xA;
        func_80091264(r + D_800CE598 * 12, 0, 0, 0xC8, 0);
        func_8008F8D0(D_800CC1E0 + 0x10, r + D_800CE598 * 12);
    }
}
