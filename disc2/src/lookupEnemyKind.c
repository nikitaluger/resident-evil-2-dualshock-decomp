/* identical to func_80052AF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern unsigned char gEnemyKindTable;

/**
 * Looks up an enemy ID in the enemy kind table and returns its associated kind byte, or 0x80 if not
 * found.
 */
unsigned int lookupEnemyKind(unsigned int enemyId) {
    unsigned char *entry;

    entry = &gEnemyKindTable;
    do {
        if ((unsigned int) entry[0] == enemyId) {
            return (unsigned int) entry[1];
        }
        entry += 2;
    } while (entry[0] == 0xFF);
    return 0x80;
}
