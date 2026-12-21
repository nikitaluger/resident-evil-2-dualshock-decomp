/* identical to func_80052B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gRoomEnemyTypeA[];
extern u8 gEnemyTypeVabTable[];
extern void *gEnemyPtrRange;
typedef struct {
    void *list[1];
    u8 pad_list_end[0x4433 - 4];
    u8 result;
} Glob80052B38;
extern Glob80052B38 g_pEnemy;

/**
 * Chooses the room's enemy sound bank (VAB) by looking up the pair of room enemy type IDs in
 * gEnemyTypeVabTable, storing the pair index in gRoomEnemyVabNo. It then marks every active enemy
 * whose type matches either room type with Be_flg bit 0x2000. Called during room setup before
 * sndSysEnemSet loads the bank.
 */
void selectRoomEnemyVab(void) {
    s32 swapFlag;
    s32 vabIndex;
    u8 *pTypePair;
    u8 *pPair;
    u8 *pPairTypeB;
    u8 *pTypePairB;
    u8 *pRoomTypes;
    s32 typeA;
    u8 pairTypeA;
    u8 pairTypeB;
    void **list;
    void **endp;
    s32 matchFlag;
    s32 pairTerm;
    void *obj;
    s32 beFlags;
    s8 enemyType;

    pTypePair = gRoomEnemyTypeA;
    if (*(u16 *)pTypePair != 0)
    {
        swapFlag = 0;
        vabIndex = 0;
    }
    else
    {
        goto fail;
    }
    pPair = gEnemyTypeVabTable;
    pairTypeA = *pPair;
    typeA = *pTypePair;
    if ((pairTypeA & 0xFF) != 0xFF)
    {
        pTypePairB = pTypePair + 1;
        pairTerm = 0xFF;
        pPairTypeB = pPair + 1;
        do
        {
            if ((pairTypeA & 0xFF) == typeA)
            {
                pairTypeB = *pTypePairB;
                if (pairTypeB == 0)
                {
                    goto found;
                }
                if (pairTypeB == *pPairTypeB)
                {
                    goto found;
                }
            }
            if (*pPairTypeB == typeA)
            {
                pairTypeB = *pTypePairB;
                if (pairTypeB == 0)
                {
                    swapFlag = 1;
                    goto found;
                }
                if (pairTypeB == (pairTypeA & 0xFF))
                {
                    swapFlag = 1;
                    goto found;
                }
            }
            pPairTypeB += 2;
            pPair += 2;
            pairTypeA = *pPair;
            vabIndex += 1;
        } while (pairTypeA != pairTerm);
        g_pEnemy.result = 0xFF;
        return;
    }
fail:
    g_pEnemy.result = 0xFF;
    return;
found:
    g_pEnemy.result = vabIndex;
    list = g_pEnemy.list;
    if (gEnemyPtrRange != (void *)list)
    {
        pRoomTypes = gRoomEnemyTypeA;
        matchFlag = 1;
        endp = (void **)((u8 *)&g_pEnemy.result - 0x5F17);
        do
        {
            obj = *list;
            beFlags = *(s32 *)obj;
            if (beFlags & 1)
            {
                enemyType = *(s8 *)((u8 *)obj + 0x1FA);
                if (enemyType == *pRoomTypes)
                {
                    if (swapFlag == matchFlag)
                    {
                        *(s32 *)obj = beFlags | 0x2000;
                    }
                }
                else if (enemyType == pRoomTypes[1])
                {
                    if (swapFlag == 0)
                    {
                        *(s32 *)obj = beFlags | 0x2000;
                    }
                }
            }
            list += 1;
        } while (list != (void *)*endp);
    }
}
