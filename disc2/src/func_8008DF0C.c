s32 func_8008DF0C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;
    gte_ldsz4(arg0, arg1, arg2, arg3);
    gte_avsz4_wait();
    gte_getotz(result);
    return result;
}
