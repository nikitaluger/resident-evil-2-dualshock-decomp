/* identical to func_80096D50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void padActPrepareCmd45(void *pad);
void padActPrepareCmd4C(void *pad, u8 arg1);
void padActPrepareCmd47(void *pad, u8 arg1);

/**
 * Dispatches pad-command handling by the port's command mode (stored at +0x46).
 * Mode 2 prepares command 0x45 (clears callback and state); mode 3 prepares
 * command 0x4C and mode 4 prepares command 0x47, storing the argument byte into
 * the receive buffer and setting state to 1.
 */
void padCmdModeDispatch(u8 *pad) {
    u8 mode;

    mode = pad[0x46];
    switch (mode) {
    case 2:
        padActPrepareCmd45(pad);
        break;
    case 3:
        padActPrepareCmd4C(pad, (s8)pad[0xE4]);
        break;
    case 4:
        padActPrepareCmd47(pad, (s8)pad[0x47]);
        break;
    }
}
