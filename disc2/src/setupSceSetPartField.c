/* identical to func_800559D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct P800559D0 {
    u8 pad0[2];
    s8 idx;
    s8 kind;
    u16 val;
} P800559D0;

typedef struct S800559D0 {
    u8 pad0[0x198];
    u8 *ptr;
} S800559D0;

/**
 * Sets a selected field on an indexed SCE part record from script command data, then advances the
 * script cursor.
 */
s32 setupSceSetPartField(u8 *pSce) {
    P800559D0 *pCmd = *(P800559D0 **)(pSce + 0x1C);
    S800559D0 *pWork = *(S800559D0 **)(pSce + 0x154);
    u8 *pPart = pWork->ptr + pCmd->idx * 0xAC;
    u16 value = pCmd->val;

    switch (pCmd->kind) {
    case 2:
        *(u16 *)(pPart + 0x0) = value;
        break;
    case 3:
        *(u16 *)(pPart + 0x2) = value;
        break;
    case 0:
        *(u16 *)(pPart + 0x70) = value;
        break;
    case 1:
        *(u8 *)(pPart + 0x72) = value;
        break;
    case 4:
        *(u16 *)(pPart + 0x68) = value;
        break;
    case 5:
        *(u16 *)(pPart + 0x6A) = value;
        break;
    case 6:
        *(u16 *)(pPart + 0x6C) = value;
        break;
    }
    *(s32 *)(pSce + 0x1C) += 6;
    return 1;
}
