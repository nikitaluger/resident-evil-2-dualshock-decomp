/* identical to func_8008E134 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008E0EC(void *arg0, void *arg1, void *arg2, void *arg3, void * volatile arg4, void * volatile arg5, void * volatile arg6, void * volatile arg7, void * volatile arg8, s32 * volatile arg9) {
    s32 f1;
    s32 f2;
    s32 result;
    void *q0;
    void *q1;
    s32 *q2;
    gte_ldv3(arg0, arg1, arg2);
    gte_rtpt_wait();
    gte_ldarg_t0(q0, arg4);
    gte_ldarg_t1(q1, arg5);
    gte_ldarg_t2(q2, arg6);
    gte_stsxy3(q0, q1, (void *)q2);
    gte_getflg_v1(f1);
    gte_ldv0(arg3);
    gte_rtps_wait();
    gte_ldarg_t0(q0, arg7);
    gte_ldarg_t1(q1, arg8);
    gte_ldarg_t2(q2, arg9);
    gte_stsxy(q0);
    gte_getflg_t0(f2);
    gte_stdp(q1);
    *q2 = f2 | f1;
    gte_avsz4_b();
    gte_getotz(result);
    return result;
}
