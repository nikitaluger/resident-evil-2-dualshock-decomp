extern s32 (*pPadResetSlot)(void *);

/**
 * Advances a pad port's state machine: ticks its frame counter, handles retry/wait states, invokes the
 * close callback when ready, and clears the output buffer when the port is not in the active response
 * state.
 */
void updatePadPortState(u8 *port) {
    s32 state;

    state = port[0x46];
    *(s32 *)(port + 0x4C) += 1;
    if (state != 0) {
        if (state == 1) {
            u32 retryCount;
            retryCount = port[0x4A];
            if (retryCount >= 2) {
                port[0x49] = 2;
                port[0x46] = 0xFF;
                return;
            }
            port[0x4A] = retryCount + 1;
            return;
        }
        {
            u32 waitCount;
            waitCount = port[0x4A];
            if (waitCount < 4) {
                port[0x4A] = waitCount + 1;
                return;
            }
        }
        if (port[0x49] != 0) {
            pPadResetSlot(port);
        }
    }
    if (*(u8 *)(*(u32 *)(port + 0x3C)) != 0xF3) {
        ((u8 *)*(u8 **)(port + 0x30))[0] = 0xFF;
        ((u8 *)*(u8 **)(port + 0x30))[1] = 0;
        port[0xE8] = 0;
    }
}
