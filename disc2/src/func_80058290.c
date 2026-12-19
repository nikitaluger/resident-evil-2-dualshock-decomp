/* identical to func_800582B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int func_8002ADDC(void);

int func_80058290(SCE_TASK *pSce) {
    ((int (*)(void)) func_8002ADDC)();
    pSce->Data++;
    return 1;
}
