/* identical to func_800389E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned int Be_flg;
} ENEMY;

typedef struct {
    ENEMY **ppEnemy_end;
    unsigned char pad[0x1ADC];
    ENEMY *pEnemy[1];
} GLOBAL;

extern GLOBAL gEnemyPtrRange;

int checkEnemyOverlap(void *, ENEMY *, ENEMY *);

/**
 * Checks whether any other active enemy overlaps the given enemy at the probe position. Returns 1 when
 * another active enemy blocks the position, otherwise 0.
 */
unsigned int checkEnemyOverlapAtPos(void *probePos, ENEMY *self) {
    ENEMY *other;
    ENEMY **slot;

    if ((self->Be_flg & 2) != 0) {
        return 0;
    }
    for (slot = gEnemyPtrRange.pEnemy; slot != gEnemyPtrRange.ppEnemy_end; slot++) {
        other = *slot;
        if ((self != other) && ((other->Be_flg & 1) != 0) && (checkEnemyOverlap(probePos, self, other) != 0)) {
            return 1;
        }
    }
    return 0;
}
