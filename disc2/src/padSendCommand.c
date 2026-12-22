/* identical to func_80097DD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Flush the queued pad command block: when the pending byte at 0x49 is set, clear the command/status fields and fill the six-byte command area at 0x5D with 0xFF, then drop the pending flag. */ void padSendCommand(u8 *pad) {
    s32 cmdCount;
    u8 *cmdByte;
    s32 fillByte;

    if (pad[0x49] != 0) {
        cmdByte = pad + 0x5D;
        fillByte = 0xFF;
        cmdCount = 5;
        pad[0x49] = 0;
        pad[0x46] = 0;
        *(s16 *)(pad + 0xE6) = 0;
        *(s32 *)(pad + 0x14) = 0;
        *(s32 *)(pad + 0x18) = 0;
        pad[0xE3] = 0;
        pad[0xE4] = 0;
        *(s16 *)(pad + 0xE6) = 0;
        pad[0xE9] = 0;
        pad[0xEA] = 0;
        *(s32 *)pad = 0;
        *(s32 *)(pad + 4) = 0;
        *(s32 *)(pad + 8) = 0;
        do {
            *cmdByte = fillByte;
            cmdCount -= 1;
            cmdByte += 1;
        } while (cmdCount >= 0);
    }
}
