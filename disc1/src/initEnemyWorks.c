extern u8 gEnemyNum;
extern char gGame[];
extern char *gRodemBufPtr;

/**
 * Initialises the enemy work pool for a room: it carves one 0x248-byte work block per enemy out of the
 * room buffer (gRodemBufPtr), stores each block pointer in the enemy work table at G+0x3C30, clears
 * the first word of every block, and records the table's end pointer at G+0x214C.
 */
void initEnemyWorks(void) {
    u32 workPtr;
    u32 enemyCount;
    s8 *game = (s8 *)gGame;
    u32 enemyWorkSize = 0x248;
    s32 index;

    enemyCount = gEnemyNum;
    index = -1;
    workPtr = (u32)gRodemBufPtr;
    gRodemBufPtr = (char *)(workPtr + enemyCount * enemyWorkSize);

    do {
        *(u32 *)(game + 0x3C30 + (index + 1) * 4) = workPtr;
        *(s32 *)workPtr = 0;
        workPtr += enemyWorkSize;
        index++;
    } while (--enemyCount != 0);

    *(u32 *)(game + 0x214C) = (u32)(game + 0x3C34 + index * 4);
}
