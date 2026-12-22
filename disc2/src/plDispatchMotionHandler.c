/* identical to func_8004006C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef void (*Fn)(void *, s32, s32);

typedef struct {
    Fn tbl[0x636];
    s32 flags;
} Work;

extern Work padTrigger;

/**
 * Dispatches the player's current motion handler from the padTrigger table using the motion index,
 * passing the player's motion parameters.
 */
void plDispatchMotionHandler(void *player) {
    padTrigger.flags |= 0x40;
    *(s32 *)player &= ~4;
    padTrigger.tbl[((u8 *)(*(void **)((u8 *)player + 0x1B4)))[8]](player, *(s32 *)((u8 *)player + 0x188), *(s32 *)((u8 *)player + 0x18C));
}
