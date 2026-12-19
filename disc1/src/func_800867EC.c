extern volatile s32 D_800ACD00;
extern void (*D_800ACCE0[])(void);

void func_800867EC(void) {
    s32 i;

    D_800ACD00++;
    for (i = 0; i < 8; i++) {
        if (D_800ACCE0[i] != 0) {
            D_800ACCE0[i]();
        }
    }
}
