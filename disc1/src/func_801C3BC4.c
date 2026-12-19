s32 func_80095814(u8 *arg0);

s32 func_801C3BC4(s32 arg0) {
    u8 buf[6] = "bu00:";

    buf[2] += arg0;
    return func_80095814(buf) ^ 1;
}
