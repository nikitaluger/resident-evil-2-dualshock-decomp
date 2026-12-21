extern void *(*getPadPort)();

/**
 * Reads the current state of the pad port (PSY-Q libpad PadGetState). When the port reports a pending
 * change or error it maps the raw state byte: 2 and 3 become 1, 6 becomes 4; otherwise the raw state
 * is returned.
 */
u8 padGetState(void) {
    u8 *port;
    u8 state;

    port = getPadPort();
    if ((*(u32 *)(port + 0x34) & 0xFFFF0000) ||
        (port != *(u8 **)(port + 0x10) && port[0x38] != 0) ||
        (*(*(u8 **)(port + 0x30)) != 0)) {
        state = port[0x49];
        switch (state) {
        case 3:
            return 1;
        case 2:
            return 1;
        case 6:
            return 4;
        }
    }
    return port[0x49];
}
