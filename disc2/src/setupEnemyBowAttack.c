/* identical to func_80044044 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
void setupBowParts(u8 *enemyWork, s32 partIdx);
void checkItemUsable(u32 partKind, s32 unk);

/**
 * Enemy setup: clears the climb flag, configures its three bow parts, and
 * re-checks item usability for its current part kind.
 */
void setupEnemyBowAttack(u8 *enemyWork) {
    gActorClimbFlag[0] &= 0xFFFE;
    setupBowParts(enemyWork, 0);
    setupBowParts(enemyWork, 1);
    setupBowParts(enemyWork, 2);
    checkItemUsable(*(u16 *)(enemyWork + 0x10E) & 0xFFF, 0);
    checkItemUsable(*(u16 *)(enemyWork + 0x10E) & 0xFFF, 0);
    checkItemUsable(*(u16 *)(enemyWork + 0x10E) & 0xFFF, 0);
}
