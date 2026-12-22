extern u8 gRecentEnemyTypes[];
extern u8 enemyVabTable[];
extern void *ppEnemyEnd;
typedef struct {
    void *list[1];
    u8 pad_list_end[0x4433 - 4];
    u8 result;
} Glob80052B38;
extern Glob80052B38 gEnemy1Ptr;

/**
 * Looks up the enemy VAB id for the current pair of recently spawned enemy types, stores it in the
 * enemy VAB id global, and sets the 0x2000 flag on the matching live enemy objects.
 */
void selectEnemyVab(void) {
    s32 pairSwapped;
    s32 vabId;
    u8 *recentTypes;
    u8 *groupPtr;
    u8 *groupPartner;
    u8 *recentTypes1;
    u8 *recentTypesBase;
    s32 recentType0;
    u8 groupType;
    u8 recentType1;
    void **list;
    void **listEndPtr;
    s32 constOne;
    s32 tableTerminator;
    void *object;
    s32 objectFlags;
    s8 objectType;

    recentTypes = gRecentEnemyTypes;
    if (*(u16 *)recentTypes != 0)
    {
        pairSwapped = 0;
        vabId = 0;
    }
    else
    {
        goto fail;
    }
    groupPtr = enemyVabTable;
    groupType = *groupPtr;
    recentType0 = *recentTypes;
    if ((groupType & 0xFF) != 0xFF)
    {
        recentTypes1 = recentTypes + 1;
        tableTerminator = 0xFF;
        groupPartner = groupPtr + 1;
        do
        {
            if ((groupType & 0xFF) == recentType0)
            {
                recentType1 = *recentTypes1;
                if (recentType1 == 0)
                {
                    goto found;
                }
                if (recentType1 == *groupPartner)
                {
                    goto found;
                }
            }
            if (*groupPartner == recentType0)
            {
                recentType1 = *recentTypes1;
                if (recentType1 == 0)
                {
                    pairSwapped = 1;
                    goto found;
                }
                if (recentType1 == (groupType & 0xFF))
                {
                    pairSwapped = 1;
                    goto found;
                }
            }
            groupPartner += 2;
            groupPtr += 2;
            groupType = *groupPtr;
            vabId += 1;
        } while (groupType != tableTerminator);
        gEnemy1Ptr.result = 0xFF;
        return;
    }
fail:
    gEnemy1Ptr.result = 0xFF;
    return;
found:
    gEnemy1Ptr.result = vabId;
    list = gEnemy1Ptr.list;
    if (ppEnemyEnd != (void *)list)
    {
        recentTypesBase = gRecentEnemyTypes;
        constOne = 1;
        listEndPtr = (void **)((u8 *)&gEnemy1Ptr.result - 0x5F17);
        do
        {
            object = *list;
            objectFlags = *(s32 *)object;
            if (objectFlags & 1)
            {
                objectType = *(s8 *)((u8 *)object + 0x1FA);
                if (objectType == *recentTypesBase)
                {
                    if (pairSwapped == constOne)
                    {
                        *(s32 *)object = objectFlags | 0x2000;
                    }
                }
                else if (objectType == recentTypesBase[1])
                {
                    if (pairSwapped == 0)
                    {
                        *(s32 *)object = objectFlags | 0x2000;
                    }
                }
            }
            list += 1;
        } while (list != (void *)*listEndPtr);
    }
}
