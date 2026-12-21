typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x1CC];
    unsigned short Sce_flg;
} WORK;

/**
 * Executes a 4-byte flag command from the scene command stream: byte 1 selects the operation (0 = OR,
 * 1 = assign, 2 = XOR) applied with the 16-bit value at bytes 2-3 to the scene work's Sce_flg, then
 * the cursor advances by 4. Always returns 1.
 */
int sceExecFlagCommand(SCE_TASK *pSce) {
    unsigned char *pCmd;
    WORK *pSceWork;
    unsigned short value;

    pCmd = pSce->Data;
    value = *(unsigned short *) (pCmd + 2);
    if (pCmd[1] == 1) goto equal;
    if (pCmd[1] == 0) goto or;
    if (pCmd[1] == 2) goto xor;
    goto done;
or:
    pSceWork = (WORK *) pSce->pWork;
    pSceWork->Sce_flg |= value;
    goto done;
equal:
    ((WORK *) pSce->pWork)->Sce_flg = value;
    goto done;
xor:
    pSceWork = (WORK *) pSce->pWork;
    pSceWork->Sce_flg ^= value;
done:
    pSce->Data += 4;
    return 1;
}
