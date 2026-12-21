typedef struct {
    u8 pad_00[0xA8];
    s32 eventHook;
} DsEventWork;

extern DsEventWork D_800DCC04;

/**
 * Sets the DS event callback hook and returns the previous hook value.
 */
s32 setDsEventHook(s32 hook) {
    s32 previousHook;

    previousHook = D_800DCC04.eventHook;
    D_800DCC04.eventHook = hook;
    return previousHook;
}
