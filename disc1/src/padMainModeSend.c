/**
 * Prepares the pad port's main-mode command packet: depending on the port state it selects command
 * 0x44 (2-byte payload at port+0x51) or 0x4D (6-byte payload at port+0x5D), pointing the send buffer
 * at the payload and setting the command length.
 */
void padMainModeSend(u8 *port) {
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
