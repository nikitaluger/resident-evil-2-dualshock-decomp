/* identical to func_80095D30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *(*gPadWritePort)();

/**
 * Returns the controller/card port state from gPadWritePort, normalizing busy/error states (3/2->1,
 * 6->4) when the port reports an active transfer or error condition.
 */
u8 PadGetState(void) {
    u8 *port;
    u8 state;

    port = gPadWritePort();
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
