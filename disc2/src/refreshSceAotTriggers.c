/* identical to func_8005264C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gRoomWork;
extern void *gEnemyPtrRange;
extern s32 gGameStatusFlag;
extern s16 D_800CFCBC;
extern s16 gPlayerLife[];
extern struct { void * value; } g_pEnemy;
extern u8 gObjectModelWork[];

void checkSceAotTriggers(void *, s32, s32);

/**
 * Re-checks the SCE AOT (area-of-trigger) regions for the player, every active enemy and every active
 * object model, plus the current enemy pointer. Each actor's AOT hit slot is cleared just before
 * checkSceAotTriggers runs, so trigger handlers see a fresh state. Runs once per frame from the main
 * update as long as the player is alive.
 */
void refreshSceAotTriggers(void) {
    s16 *pCur;
    s16 **ppEnemy;
    u8 *pObj;
    u8 *pObjEnd;

    pCur = gPlayerLife;
    if (*pCur >= 0) {
        D_800CFCBC = 0;
        if (gGameStatusFlag & 0x200000) {
            checkSceAotTriggers(pCur - 0xAB, 1, 0x10);
        }
        checkSceAotTriggers(pCur - 0xAB, 1, 0);
        ppEnemy = (s16 **)(pCur + 0x67);
        while ((void *)ppEnemy != gEnemyPtrRange) {
            pCur = *ppEnemy;
            do { if (*(s32 *)pCur & 1) {
                *(s16 *)((u8 *)pCur + 0x10C) = 0;
                checkSceAotTriggers(pCur, 2, 0);
            } } while (0);
            ppEnemy++;
        }
        pObj = gObjectModelWork;
        pObjEnd = ((u8 *)gRoomWork)[2] * 0x1F8 + pObj;
        if (pObj < pObjEnd) {
            do {
                if (*(s32 *)pObj & 1) {
                    *(s16 *)(pObj + 0x10C) = 0;
                    checkSceAotTriggers(pObj, 4, 0);
                }
                pObj += 0x1F8;
            } while (pObj < pObjEnd);
        }
        if (*(s32 *)g_pEnemy.value & 1) {
            *(s16 *)((u8 *)g_pEnemy.value + 0x10C) = 0;
            checkSceAotTriggers(g_pEnemy.value, 8, 0);
        }
    }
}
