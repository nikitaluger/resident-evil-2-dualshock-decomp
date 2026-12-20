s32 func_80096C10();
extern void (*D_800C3958)(s32);
extern s32 D_800C399C;
extern s32 D_800C39DC[];
s32 func_8009870C(s32);

void func_8009673C(void) {
    s32 (*fn)();
    s32 ret;
    s32 *p;
    pad97494_decl_v1(idx);

    p = (s32 *)pin_ptr_a1(&D_800C399C);
    idx = *p;
    fn = (s32 (*)())D_800C39DC[idx];
    *p = idx + 1;
    ret = fn();
    if (ret >= 0) {
        if (D_800C399C != 0) {
            func_8009870C(0x3C);
            if (func_80096C10() == 0) {
                D_800C3958(-3);
            }
        }
        if (D_800C399C >= 5) {
            D_800C399C -= 1;
        }
    } else {
        D_800C3958(ret);
    }
}
