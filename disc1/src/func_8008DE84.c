void func_8008DE84(u32 *arg0, u32 *arg1, u32 *arg2, s32 arg3, u32 * volatile arg4, u32 * volatile arg5, u32 * volatile arg6) {
    u32 *p4;
    u32 *p5;
    u32 *p6;
    gte_ldrgb3(arg0, arg1, arg2);
    gte_lddp(arg3);
    gte_dpct_wait();
    gte_ldarg_t0(p4, arg4);
    gte_ldarg_t1(p5, arg5);
    gte_ldarg_t2(p6, arg6);
    gte_strgb3(p4, p5, p6);
}
