/* identical to func_800389E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned int Be_flg;
} ENEMY;

typedef struct {
    ENEMY **ppEnemy_end;
    unsigned char pad[0x1ADC];
    ENEMY *pEnemy[1];
} GLOBAL;

extern GLOBAL D_800CE2EC;

int func_800352F4(void *, ENEMY *, ENEMY *);

unsigned int func_80038A04(void *pPos, ENEMY *pEm) {
    ENEMY *pEm2;
    ENEMY **ppEm;

    if ((pEm->Be_flg & 2) != 0) {
        return 0;
    }
    for (ppEm = D_800CE2EC.pEnemy; ppEm != D_800CE2EC.ppEnemy_end; ppEm++) {
        pEm2 = *ppEm;
        if ((pEm != pEm2) && ((pEm2->Be_flg & 1) != 0) && (func_800352F4(pPos, pEm, pEm2) != 0)) {
            return 1;
        }
    }
    return 0;
}
