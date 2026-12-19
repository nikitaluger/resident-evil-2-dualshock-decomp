/* identical to func_80056DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int func_80056DD0(SCE_TASK *pSce) {
    volatile unsigned int Dead[3];
    unsigned int v25d;
    unsigned int k91;

    Dead[0] = 0x8C;
    do {
        v25d = 0x25D;
        k91 = 0x91;
    } while (0);
    Dead[1] = v25d;
    Dead[1] = 0x1F4;
    Dead[2] = 0;
    Dead[2] = -0x19;
    Dead[1] = 0x109;
    Dead[0] = k91;
    Dead[0] = k91;
    Dead[2] = -0x32;
    pSce->Data++;
    return 1;
}
