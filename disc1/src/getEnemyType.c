extern unsigned char gEnemyTypeTable;

/**
 * Looks up an enemy id in the (id, type) byte-pair table gEnemyTypeTable and returns the paired type
 * byte, or 0x80 when the id has no entry. A 0xFF id is a skip sentinel: the scan continues with the
 * next pair, and a 0x00 id ends the table.
 */
unsigned int getEnemyType(unsigned int enemyId) {
    unsigned char *pEntry;

    pEntry = &gEnemyTypeTable;
    do {
        if ((unsigned int) pEntry[0] == enemyId) {
            return (unsigned int) pEntry[1];
        }
        pEntry += 2;
    } while (pEntry[0] == 0xFF);
    return 0x80;
}
