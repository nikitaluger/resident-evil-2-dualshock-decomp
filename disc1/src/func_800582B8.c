typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int endLineScreenOt(void);

int func_800582B8(SCE_TASK *pSce) {
    ((int (*)(void)) endLineScreenOt)();
    pSce->Data++;
    return 1;
}
