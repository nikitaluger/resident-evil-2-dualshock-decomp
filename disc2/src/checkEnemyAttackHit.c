/* Enemy attack volume: a cylinder centred at X/Y/Z with horizontal radius At_w
 * and vertical half-height At_h (the remaining fields belong to the attack code). */
typedef struct {
    s32 X;              /* 0x00: centre */
    s32 Y;              /* 0x04 */
    s32 Z;              /* 0x08 */
    u16 W;              /* 0x0C */
    u16 D;              /* 0x0E */
    s16 Ofs_x;          /* 0x10 */
    s16 Ofs_z;          /* 0x12 */
    s16 Ofs_y;          /* 0x14 */
    u16 At_w;           /* 0x16: attack radius */
    u16 At_d;           /* 0x18 */
    u16 At_h;           /* 0x1A: attack half-height */
    s16 Atw_x;          /* 0x1C */
    s16 Atw_z;          /* 0x1E */
} AT_DATA;

/* One actor's work area (only the fields this hit test needs are named). */
typedef struct {
    u32 Be_flg;         /* 0x00: bit 0 = active, bit 1 = attack check disabled */
    u8 pad4[0x80];
    AT_DATA Atd[4];     /* 0x84: attack volumes */
    u8 pad104[0xE4];
    s32 nOba;           /* 0x1E8: number of valid Atd entries */
    u8 pad1EC[0x30];
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x214C];
    ENEMY_WORK **ppEnemy_end; /* 0x214C: end of the used pEnemy slots */
    u8 pad2150[0x18C0];
    u8 pad3A10[0x21C];
    ENEMY_WORK *pEnemy[34];   /* 0x3C2C: actor work pointers */
} GLOBAL;

extern GLOBAL gGpuWork;
extern ENEMY_WORK gPlayerWork;  /* the player, at gGpuWork + 0x3A10 */
extern s32 g_attackBoxCount;    /* scratch countdown of attack boxes left */
s32 isqrt(s32);

/**
 * Tests a point against the attack volumes of every active enemy: walks the
 * pEnemy list, and for each enemy with Be_flg bit 0 set and bit 1 clear checks
 * its nOba AT_DATA cylinders (radius At_w, half-height At_h) around the point,
 * requiring both horizontal and vertical overlap.  Returns 2 when the first hit
 * is the player, 1 for any other enemy, and 0 when nothing is hit.
 */
s32 checkEnemyAttackHit(ShortVec3 *pPos, s32 radius, s32 height) {
    GLOBAL *pG;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 hRange;
    s32 dy;
    AT_DATA *pAtd;
    ENEMY_WORK *pEnemy;
    ENEMY_WORK **ppEnemy;

    pG = &gGpuWork;
    ppEnemy = (*pG).pEnemy;
    if ((*pG).ppEnemy_end != ppEnemy) {
        do {
            pEnemy = *ppEnemy;
            if ((pEnemy->Be_flg & 1) != 0) {
                pAtd = pEnemy->Atd;
                if ((pEnemy->Be_flg & 2) == 0) {
                    g_attackBoxCount = pEnemy->nOba;
nOb_test:
                    if (--g_attackBoxCount < 0) goto nOb_end;
                    dist = radius + pAtd->At_w;
                    dx = pAtd->X - pPos->x;
                    if ((u32)(dx + dist) <= (u32)(dist * 2)) {
                        dz = pAtd->Z - pPos->z;
                        if (((u32)(dz + dist) <= (u32)(dist * 2)) && (0 < (dist -= isqrt(dx * dx + dz * dz)))) {
                            hRange = (u32)pAtd->At_h + height;
                            dy = pAtd->Y - pPos->y;
                            if ((-hRange < dy) && (dy < hRange)) {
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
        } while (ppEnemy != (*pG).ppEnemy_end);
    }
    return 0;
}
