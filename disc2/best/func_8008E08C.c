/* identical to func_8008E0D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008E08C(void *arg0, void *arg1, void *arg2, void *arg3, void * volatile arg4, void * volatile arg5, void * volatile arg6, s32 * volatile arg7) {
    s32 flag;
    s32 result;
    void *q0;
    void *q1;
    s32 *q2;
    s32 *q3;
    gte_ldv0(arg0);
    gte_ldv1(arg1);
    gte_ldv2(arg2);
    gte_rtpt_wait();
    gte_ldarg_t0(q0, arg4);
    gte_ldarg_t1(q1, arg5);
    gte_ldarg_t2(q2, arg6);
    gte_ldarg_t3(q3, arg7);
    gte_stsxy3(arg3, q0, q1);
    gte_getflg_t0(flag);
    gte_stdp(q2);
    *q3 = flag;
    gte_avsz3_b();
    gte_getotz(result);
    return result;
}
