typedef struct {
    unsigned int Be_flg;
    unsigned int Routine_word;
    unsigned char Id;
    unsigned char pad9[0x105];
    unsigned short Type;
    unsigned char pad110[0x3C];
    unsigned char Move_no;
    unsigned char pad14D[0xB];
    short Timer0;
    unsigned short Timer1;
    unsigned char pad15C[0x70];
    unsigned short Sce_flg;
} ENEMY_WORK;

typedef struct {
    void **pEm;
    void **ppEnemy_end;
    unsigned char pad8[0x1AE4 - 8];
    void *pEnemy[1];
} GLOBAL;

extern GLOBAL gPlayerEm;
extern int gStopFlags[];

/**
 * Initialization pass over the active enemy list during room setup: for each active enemy it
 * temporarily clears the type's high bit and calls the enemy type's init routine from the dispatch
 * table, re-seeding the routine word and calling it again when the enemy timer requests a new routine.
 * Restores the type bits and the global stop flag afterwards.
 */
void Em_init_move(void) {
    ENEMY_WORK **ppEm;
    void **tbl;
    ENEMY_WORK **ppEm_cur;
    int Stop_save;
    unsigned short Type_save;
    unsigned short Type_hi;
    int Timer0_save;
    unsigned int Routine;
    ENEMY_WORK *pEm;

    if ((gStopFlags[0] & 0x20000000) != 0) {
        gStopFlags[0] &= 0xDFFFFFFF;
        Stop_save = 1;
    } else {
        Stop_save = 0;
    }
    ppEm = (ENEMY_WORK **) gPlayerEm.pEnemy + 1;
    if (gPlayerEm.ppEnemy_end != (void **)ppEm) {
        ppEm_cur = (ENEMY_WORK **) &gPlayerEm.pEm;
        tbl = (void **)ppEm + 0x11;
        do {
            pEm = *ppEm;
            *ppEm_cur = pEm;
            if ((pEm->Be_flg & 1) != 0) {
                Type_save = pEm->Type;
                pEm->Type = Type_save & 0x7FFF;
                Type_hi = Type_save & 0x8000;
                Timer0_save = pEm->Timer0;
                ((void (*)(ENEMY_WORK *)) tbl[pEm->Id])(pEm);
                if (Timer0_save != 0) {
                    Routine = ((Timer0_save & 0xFF00) - 0x100) | 4;
                    *(unsigned int *) &pEm->Routine_word = Routine;
                    pEm->Move_no = (unsigned char) Timer0_save;
                    pEm->Sce_flg = pEm->Timer1;
                    ((void (*)(ENEMY_WORK *)) tbl[pEm->Id])(pEm);
                }
                pEm->Type |= Type_hi;
            }
            ppEm++;
        } while (ppEm != (ENEMY_WORK **) gPlayerEm.ppEnemy_end);
    }
    if (Stop_save) {
        gStopFlags[0] |= 0x20000000;
    }
}
