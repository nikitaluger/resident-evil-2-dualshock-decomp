/* identical to func_800982B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gPadPorts[];

/**
 * Returns the pad I/O buffer base for the given port, using a 0xF0-byte offset for the second port.
 */
s32 *padWritePort(s32 port) {
    s32 *base;

    base = gPadPorts;
    if (port & 0xF0) {
        base = gPadPorts + 0xF0;
    }
    return base;
}
