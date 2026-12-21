/* identical to func_80097F40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Returns a pad data byte for the current command index based on pad mode and buffer bounds. Returns 0
 * or 0xFF when the requested index is unavailable.
 */
u8 padSetMode(u8 *pad) {
    s32 index;
    u8 *data;
    u8 value;
    index = pad[0x45] - 3;
    switch (pad[0x36]) {
    case 0:
        if (index < 6) {
            if (*(pad + index + 0x57) == 0) {
                return 0;
            }
        }
        if (index < pad[0x34]) {
            data = (u8 *)(*(s32 *)(pad + 0x28) + index);
            goto load;
        }
        return 0;
    load:
        return *data;
    case 0x4D:
        if (index < pad[0x35]) {
            data = (u8 *)(*(s32 *)(pad + 0x2C) + index);
            goto load;
        }
        return 0xFF;
    default:
        if (index < pad[0x35]) {
            value = *(u8 *)(*(s32 *)(pad + 0x2C) + index);
        } else {
            value = 0;
        }
        return value;
    }
}
