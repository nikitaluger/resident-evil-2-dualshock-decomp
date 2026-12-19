typedef struct {
    void **ppEnemy_end;
    unsigned char pad[0x1ADC];
    void *pEnemy[1];
} GLOBAL;

extern GLOBAL D_800CE334;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad[4];
    unsigned char Id;
} ENEMY;

int func_8001A5C0(ENEMY *pEm, ENEMY **ppWk, unsigned int Id, unsigned int Max) {
    unsigned int total;
    ENEMY *pWk;
    void **ppEm;

    total = 0;
    for (ppEm = D_800CE334.pEnemy; ppEm != D_800CE334.ppEnemy_end; ppEm++) {
        pWk = (ENEMY *) *ppEm;
        if ((pWk->Be_flg & 1) && pWk->Id == Id && pWk != pEm) {
            total++;
            if (ppWk != 0 && Max != 0) {
                *ppWk++ = pWk;
                Max--;
            }
        }
    }
    return total;
}
