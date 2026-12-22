/* identical to func_8009752C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

/**
 * Handles pad port command ACK by selecting the next command buffer/response mode based on the port state byte at +0x46.
 */
void padPortCmdAck(u8 *port) {
    u32 state;

    state = port[0x46];
    switch (state) {
        case 2:
            port[0x36] = 0x44;
            *(u8 **)(port + 0x2C) = port + 0x51;
            port[0x35] = state;
            break;
        case 3:
            port[0x36] = 0x4D;
            *(u8 **)(port + 0x2C) = port + 0x5D;
            port[0x35] = 6;
            return;
    }
}
