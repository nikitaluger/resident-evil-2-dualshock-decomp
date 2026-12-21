/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char padPorts[];

/**
 * Returns the pad port work pointer for the given port number (uses port 1 at offset 0xF0 when bit 4-7
 * set).
 */
s32 *padGetPort(s32 portNum) {
    s32 *port;

    port = padPorts;
    if (portNum & 0xF0) {
        port = padPorts + 0xF0;
    }
    return port;
}
