typedef struct {
    u8 pad00[0x36];
    u8 f36;
    u8 pad37[5];
    u8 *f3C;
} S9786C;

s32 func_80096A24(S9786C *arg0, s32 arg1);
extern s32 (*D_800C39A4)(S9786C *arg0, s32 arg1);

s32 func_8009786C(S9786C *arg0) {
    s32 var_a1 = 0;
    s32 result;

    if ((arg0->f3C[0] >> 4) == 8) {
        var_a1 = arg0->f36 == 0;
    }
    result = func_80096A24(arg0, D_800C39A4(arg0, var_a1) & 0xFF);
    if (result == 0x5A || result == 0 || result < 0) {
        return result;
    }
    return -9;
}
