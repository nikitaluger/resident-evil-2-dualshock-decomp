typedef struct {
    unsigned int Be_flg;
} ENEMY;

typedef struct {
    ENEMY **ppEnemy_end;
    unsigned char pad[0x1ADC];
    ENEMY *pEnemy[1];
} GLOBAL;

extern GLOBAL D_800CE334;

int func_800352D8(void *, ENEMY *, ENEMY *);

unsigned int func_800389E8(void *pPos, ENEMY *pEm) {
    ENEMY *pEm2;
    ENEMY **ppEm;

    if ((pEm->Be_flg & 2) != 0) {
        return 0;
    }
    for (ppEm = D_800CE334.pEnemy; ppEm != D_800CE334.ppEnemy_end; ppEm++) {
        pEm2 = *ppEm;
        if ((pEm != pEm2) && ((pEm2->Be_flg & 1) != 0) && (func_800352D8(pPos, pEm, pEm2) != 0)) {
            return 1;
        }
    }
    return 0;
}
