extern s32 (*gPadSendCommand)(void *);

/**
 * Advances one pad port's state machine by a step: counts elapsed polls,
 * handles the retry/timeout states, sends the queued command when needed and
 * fills the response buffer with an error when the pad did not answer.
 */
void updatePadPortState(u8 *port) {
    s32 state;

    state = port[0x46];
    *(s32 *)(port + 0x4C) += 1;
    if (state != 0) {
        if (state == 1) {
            u32 retries;
            retries = port[0x4A];
            if (retries >= 2) {
                port[0x49] = 2;
                port[0x46] = 0xFF;
                return;
            }
            port[0x4A] = retries + 1;
            return;
        }
        {
            u32 retries;
            retries = port[0x4A];
            if (retries < 4) {
                port[0x4A] = retries + 1;
                return;
            }
        }
        if (port[0x49] != 0) {
            gPadSendCommand(port);
        }
    }
    if (*(u8 *)(*(u32 *)(port + 0x3C)) != 0xF3) {
        ((u8 *)*(u8 **)(port + 0x30))[0] = 0xFF;
        ((u8 *)*(u8 **)(port + 0x30))[1] = 0;
        port[0xE8] = 0;
    }
}
