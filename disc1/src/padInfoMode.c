extern void *(*pPadGetPort)(void);

/**
 * PSY-Q LIBPAD PadInfoMode: gets the pad driver's port state (the port argument is forwarded
 * implicitly in $a0 to pPadGetPort) and returns the controller information selected by mode:
 * controller ID (1), extended ID (2), a capability byte (3), an actuator-map entry (4, indexed by
 * param), or a driver status word (0x64). Returns 0 for an unknown mode or an out-of-range actuator
 * index.
 */
s32 padInfoMode(s32 port, s32 mode, s32 param) {
    u8 *portState;

    portState = pPadGetPort();
    switch (mode) {
    case 1:
        return portState[0xE8];
    case 2:
        return *(u16 *)(portState + 0xE6);
    case 3:
        return portState[0xE4];
    case 4:
        if (param < 0) {
            return portState[0xE3];
        }
        if (param < (s32)portState[0xE3]) {
            return *(u16 *)(*(s32 *)portState + param * 2);
        }
        return 0;
    case 0x64:
        return *(s32 *)(portState + 0x4C);
    default:
        return 0;
    }
}
