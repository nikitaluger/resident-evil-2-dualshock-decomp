typedef void (*CODE_PTR)();

extern CODE_PTR gEnemyCmdTable[24][8];

/* Looks up the enemy AI command handler in gEnemyCmdTable[routine][command] and calls it with (pEnemyWork, kan, seq). */ void runEnemyCommand(void *pEnemyWork, unsigned int kan, unsigned int seq) {
    gEnemyCmdTable[*(unsigned char *) ((char *) pEnemyWork + 8)][*(unsigned char *) ((char *) pEnemyWork + 5)](pEnemyWork, kan, seq);
}
