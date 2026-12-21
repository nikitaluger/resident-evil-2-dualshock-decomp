typedef void (*PadTriggerFn)(void *, s32, s32);

typedef struct {
    PadTriggerFn tbl[0x636];
    s32 flags;
} PadTriggerWork;

extern PadTriggerWork gPadTrigger;

/**
 * Dispatches a pad-triggered message: sets the pad-trigger flag, clears
 * status bit 4 on the work, then calls the handler indexed 0x40 + message
 * byte from the pad trigger function table.
 */
void dispatchPadTriggerPlus(void *pWork) {
    u8 *pMsg;

    gPadTrigger.flags |= 0x40;
    *(s32 *)pWork &= ~4;
    pMsg = (u8 *)*(void **)((u8 *)pWork + 0x1B4);
    gPadTrigger.tbl[0x40 + pMsg[8]](pWork, *(s32 *)((u8 *)pWork + 0x188), *(s32 *)((u8 *)pWork + 0x18C));
}
