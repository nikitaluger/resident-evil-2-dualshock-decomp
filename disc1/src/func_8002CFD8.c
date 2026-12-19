void func_8002CFD8(s32 *arg0) {
    s32 n;
    s32 base;
    s32 *q;

    n = arg0[1];
    q = arg0 + 2;
    base = (s32)q;
    do {
        q[0] += base;
        q[2] += base;
        q[4] += base;
        q[6] += base;
        q += 7;
    } while (--n);
}
