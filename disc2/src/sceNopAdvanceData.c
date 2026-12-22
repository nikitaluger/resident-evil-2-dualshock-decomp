/* identical to func_80056DF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

/**
 * No-op SCE script command: advances the task data pointer by one byte and returns 1 (the volatile
 * dead writes are leftover stack noise preserved for matching).
 */
int sceNopAdvanceData(SCE_TASK *task) {
    volatile unsigned int Dead[3];
    unsigned int deadA;
    unsigned int deadB;

    Dead[0] = 0x8C;
    do {
        deadA = 0x25D;
        deadB = 0x91;
    } while (0);
    Dead[1] = deadA;
    Dead[1] = 0x1F4;
    Dead[2] = 0;
    Dead[2] = -0x19;
    Dead[1] = 0x109;
    Dead[0] = deadB;
    Dead[0] = deadB;
    Dead[2] = -0x32;
    task->Data++;
    return 1;
}
