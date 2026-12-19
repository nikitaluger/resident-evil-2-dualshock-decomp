extern char dieDemo[];

void func_801900DC(void) {
    ((void (**)(void))(dieDemo + 0x18))[*(u16 *)0x80193872]();
}
