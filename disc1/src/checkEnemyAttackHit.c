typedef struct {
    s32 X;          /* 0x00: attack box centre X */
    s32 Y;          /* 0x04: attack box centre Y */
    s32 Z;          /* 0x08: attack box centre Z */
    u8 padC[0xA];
    u16 At_w;       /* 0x16: attack radius (half width) */
    u8 pad18[2];
    u16 At_h;       /* 0x1A: attack half height */
    u8 pad1C[4];
} AT_DATA;

typedef struct {
    u32 Be_flg;     /* 0x00: bit 0 = active, bit 1 = attack boxes disabled */
    u8 pad4[0x80];
    AT_DATA Atd[1]; /* 0x84: attack boxes, nOba of them */
    u8 padA4[0x144];
    s32 nOba;       /* 0x1E8: number of attack boxes */
    u8 pad1EC[0x30];
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x214C];
    ENEMY_WORK **ppEnemy_end; /* 0x214C: end of the active enemy pointer list */
    u8 pad2150[0x18C0];
    u8 pad3A10[0x21C];        /* 0x3A10: player work (gPlayerWork) */
    ENEMY_WORK *pEnemy[1];    /* 0x3C2C: active enemy pointer list */
} G_t;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

extern G_t gGame;
extern ENEMY_WORK gPlayerWork;
extern s32 gObaBoxCount;
s32 SquareRoot0(s32);

/**
 * Tests a point against the attack boxes of every active enemy. Each box is a
 * cylinder of radius radius + At_w and half height height + At_h, so a hit means
 * the point is inside it; returns 2 when the hit enemy is the player, 1 for
 * another enemy, and 0 when nothing is hit.
 */
u32 checkEnemyAttackHit(SVECTOR *pPos, s32 radius, s32 height) {
    G_t *pG;
    s32 dx;
    s32 dz;
    s32 reach;
    s32 halfH;
    s32 dy;
    AT_DATA *pAtd;
    ENEMY_WORK *pEnemy;
    ENEMY_WORK **ppEnemy;

    pG = &gGame;
    ppEnemy = pG->pEnemy;
    if (pG->ppEnemy_end != ppEnemy) {
        do {
            pEnemy = *ppEnemy;
            if ((pEnemy->Be_flg & 1) != 0) {
                pAtd = pEnemy->Atd;
                if ((pEnemy->Be_flg & 2) == 0) {
                    gObaBoxCount = pEnemy->nOba;
nOb_test:
                    if (--gObaBoxCount < 0) goto nOb_end;
                    reach = radius + pAtd->At_w;
                    dx = pAtd->X - pPos->vx;
                    if ((u32)(dx + reach) <= (u32)(reach * 2)) {
                        dz = pAtd->Z - pPos->vz;
                        if (((u32)(dz + reach) <= (u32)(reach * 2)) && (0 < (reach -= SquareRoot0(dx * dx + dz * dz)))) {
                            halfH = (u32)pAtd->At_h + height;
                            dy = pAtd->Y - pPos->vy;
                            if ((-halfH < dy) && (dy < halfH)) {
                                if (pEnemy == &gPlayerWork) return 2;
                                return 1;
                            }
                        }
                    }
                    pAtd++;
                    goto nOb_test;
nOb_end:
                    ;
                }
            }
            ppEnemy++;
        } while (ppEnemy != pG->ppEnemy_end);
    }
    return 0;
}
