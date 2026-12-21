/* identical to func_800529B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern unsigned char gObjWorkBase;
extern int D_800D8C70;

void func_8005298C(void) {
    unsigned int i;
    unsigned char *pTask;
    int minus;

    i = 14;
    minus = -1;
    pTask = &gObjWorkBase;
    do {
        i--;
        *(signed char *) (pTask - 5) = (signed char) i;
        *(signed char *) (pTask - 7) = 0;
        *(signed char *) (pTask - 6) = 0;
        *(signed char *) (pTask - 4) = minus;
        *(signed char *) pTask = minus;
        pTask += 0x174;
    } while (i != 0);
    D_800D8C70 = 0x138201C3;
}
