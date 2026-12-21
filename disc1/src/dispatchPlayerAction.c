/* identical to dispatchPlayerMotion (matched), with its names changed by decompdecomp */
typedef void (*Fn3)(void *, s32, s32);

typedef struct {
    Fn3 tbl[0x636];
    s32 flags;
} Work;

extern Work gPadTrigger;
extern Fn3 playerActionRoutines[];

/**
 * Sets the pad-trigger flag and calls the player's current action handler from playerActionRoutines,
 * keyed by the state byte at pPlayer+5, passing pPlayer and two of its fields (0x108, 0x17C).
 */
void dispatchPlayerAction(void *pPlayer) {
    gPadTrigger.flags |= 0x40;
    playerActionRoutines[((u8 *)pPlayer)[5]](pPlayer, *(s32 *)((u8 *)pPlayer + 0x108), *(s32 *)((u8 *)pPlayer + 0x17C));
}
