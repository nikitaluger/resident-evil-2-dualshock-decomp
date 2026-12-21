extern void *gEspCurrent;

/* Clears the hit reaction on the current ESP effect object: resets the hit
 * state, flag, timer and parameter, and clears bit 1 of its status word. */
/* Clears the current ESP effect's hit state after its attack connects with an enemy: hitState to 0x40, hitTimer/hitFlag/hitParam to zero, clears bit 1 of hitBits. */ void espClearHit(void) {
    Esp *espWork;

    ((Esp *) gEspCurrent)->hitState = 0x40;
    espWork = gEspCurrent;
    espWork->hitTimer = 0;
    espWork->hitFlag = 0;
    espWork->hitParam = 0;
    ((Esp *) gEspCurrent)->hitBits &= 0xFFFD;
}
