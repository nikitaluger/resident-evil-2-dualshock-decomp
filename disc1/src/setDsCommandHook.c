typedef struct {
    u8 pad_00[0xA8];
    s32 commandHook;
} DsSystemWork;

extern DsSystemWork gDoorTransitionDist;

/**
 * Sets the DS command-complete callback hook and returns the previous hook value.
 */
s32 setDsCommandHook(s32 hook) {
    s32 previousHook;

    previousHook = gDoorTransitionDist.commandHook;
    gDoorTransitionDist.commandHook = hook;
    return previousHook;
}
