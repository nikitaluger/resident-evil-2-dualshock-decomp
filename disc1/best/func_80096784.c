extern s32 (*D_800C399C)(s32);
extern s32 D_800C39E0;
extern s32 D_800C39DC[];
extern s32 (*D_800C3A20[])(s32);
s32 func_80096C58(void);
s32 func_80098754(s32 arg0);

void func_80096784(s32 arg0) {
    s32 *p;
    s32 idx;
    s32 (*cb)(s32);
    s32 res;

    p = &D_800C39DC[1];
    do { idx = *p;
    cb = D_800C3A20[idx]; } while (0);
    do { *p = idx + 1; } while (0);
    res = cb(arg0);
    if (res >= 0) {
        if (D_800C39E0 != 0) {
            func_80098754(0x3C);
            if (func_80096C58() == 0) {
                D_800C399C(-3);
            }
        }
        if (D_800C39E0 >= 5) {
            D_800C39E0 -= 1;
        }
    } else {
        D_800C399C(res);
    }
}
