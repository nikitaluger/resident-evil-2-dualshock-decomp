typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int func_8002ADDC(void);

int func_800582B8(SCE_TASK *pSce) {
    ((int (*)(void)) func_8002ADDC)();
    pSce->Data++;
    return 1;
}
