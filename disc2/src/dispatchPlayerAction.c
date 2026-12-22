typedef void (*PlayerActionHandler)(void *, s32, s32);

extern PlayerActionHandler gPlayerActionHandlers[];
extern s32 gGameStatusFlag[];

/**
 * Marks the player update as pending in the game status flags and dispatches to
 * the handler for the player's current action (the byte at +5), passing the
 * actor work and two of its stored parameters.
 */
void dispatchPlayerAction(void *actor) {
    gGameStatusFlag[0] |= 0x40;
    gPlayerActionHandlers[((u8 *)actor)[5]](actor, *(s32 *)((u8 *)actor + 0x108), *(s32 *)((u8 *)actor + 0x17C));
}
