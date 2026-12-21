/* identical to func_8002CFD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void fixupTmdObjectBases(s32 *arg0) {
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
