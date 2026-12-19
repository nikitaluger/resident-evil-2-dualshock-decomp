s32 func_8008EDEC(void *arg0, void *arg1, void *arg2, void *arg3, void * volatile arg4, void * volatile arg5, void * volatile arg6, void * volatile arg7, void * volatile arg8) {
    s32 flag;
    s32 mac;
    s32 otz;
    void *q0;
    void *q1;
    void *q2;
    void *q3;

    gte_ldv3(arg0, arg1, arg2);
    gte_rtpt_wait();
    gte_ldarg_t0(q0, arg8);
    gte_getflg_t1(flag);
    gte_nop();
    *(s32 *)q0 = flag;
    gte_nclip_b();
    gte_ldarg_t0(q0, arg4);
    gte_ldarg_t1(q1, arg5);
    gte_ldarg_t2(q2, arg6);
    gte_getmac0(mac);
    gte_nop();
    if (mac > 0) goto body;
    goto end;
body:
    gte_stsxy3_nclip(arg3, q0, q1, q2);
    gte_nop();
    gte_avsz3_b();
    gte_ldarg_t1(q3, arg7);
    gte_getotz_t0(otz);
    gte_nop();
    *(s32 *)q3 = otz;
end:
    return mac;
}
