extern unsigned char D_800D7868;
extern int D_800D8CB8;

void func_800529B4(void) {
    unsigned int i;
    unsigned char *pTask;
    int minus;

    i = 14;
    minus = -1;
    pTask = &D_800D7868;
    do {
        i--;
        *(signed char *) (pTask - 5) = (signed char) i;
        *(signed char *) (pTask - 7) = 0;
        *(signed char *) (pTask - 6) = 0;
        *(signed char *) (pTask - 4) = minus;
        *(signed char *) pTask = minus;
        pTask += 0x174;
    } while (i != 0);
    D_800D8CB8 = 0x138201C3;
}
