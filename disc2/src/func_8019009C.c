extern unsigned char func_801936D4[];
extern void func_801900DC(void);
extern void func_80031FB0(int);

void func_8019009C(void) {
    *(short *)(func_801936D4 + 0x19E) = 0;
    *(short *)(func_801936D4 + 0x1A0) = 0;
    while (1) {
        func_801900DC();
        func_80031FB0(1);
    }
}
