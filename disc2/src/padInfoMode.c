/* identical to func_80095DF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern void *(*gPadWritePort)(void);

/**
 * Answers a controller information query: depending on the requested mode it returns an ID/version
 * byte, the pad's data word count or one of its data words by index, or a status field from the pad
 * work area.
 */
s32 padInfoMode(s32 port, s32 mode, s32 index) {
    u8 *padWork;

    padWork = gPadWritePort();
    switch (mode) {
    case 1:
        return padWork[0xE8];
    case 2:
        return *(u16 *)(padWork + 0xE6);
    case 3:
        return padWork[0xE4];
    case 4:
        if (index < 0) {
            return padWork[0xE3];
        }
        if (index < (s32)padWork[0xE3]) {
            return *(u16 *)(*(s32 *)padWork + index * 2);
        }
        return 0;
    case 0x64:
        return *(s32 *)(padWork + 0x4C);
    default:
        return 0;
    }
}
