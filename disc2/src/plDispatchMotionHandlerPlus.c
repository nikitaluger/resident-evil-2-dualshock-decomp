/* identical to func_800400D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef void (*Fn)(void *, s32, s32);

typedef struct {
    Fn tbl[0x636];
    s32 flags;
} Work;

extern Work padTrigger;

void func_8004006C(void *arg0) {
    padTrigger.flags |= 0x40;
    *(s32 *)arg0 &= ~4;
    padTrigger.tbl[((u8 *)(*(void **)((u8 *)arg0 + 0x1B4)))[8]](arg0, *(s32 *)((u8 *)arg0 + 0x188), *(s32 *)((u8 *)arg0 + 0x18C));
}

/**
 * Dispatches the player's current motion handler from the alternate (+0x40) padTrigger table bank
 * using the motion index, passing the player's motion parameters.
 */
void plDispatchMotionHandlerPlus(void *player) {
    padTrigger.flags |= 0x40;
    *(s32 *)player &= ~4;
    padTrigger.tbl[0x40 + ((u8 *)(*(void **)((u8 *)player + 0x1B4)))[8]](player, *(s32 *)((u8 *)player + 0x188), *(s32 *)((u8 *)player + 0x18C));
}
