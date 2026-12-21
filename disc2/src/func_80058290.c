/* identical to func_800582B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int detachLinePacket(void);

int func_80058290(SCE_TASK *pSce) {
    ((int (*)(void)) detachLinePacket)();
    pSce->Data++;
    return 1;
}
