/* identical to func_800598A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gSeqCounter[];
extern u8 gBgmExpByte0;
extern u8 gBgmExpByte1;
extern s32 gMainVabBodySize;
extern s32 gRoomVabSize;

/**
 * Initialises sound-driver state at game start: clears the room and main VAB sizes, marks the BGM
 * expansion bytes unused, and resets the three sequence slots to their idle values.
 */
void sndInitSeqState(void) {
    s32 slot;

    gRoomVabSize = 0;
    gMainVabBodySize = 0;
    gBgmExpByte1 = 0xFF;
    gBgmExpByte0 = 0xFF;
    slot = 3;
    do {
        slot--;
        *(s32 *)(gSeqCounter + (slot * 8)) = -0x100;
        *(s32 *)(gSeqCounter + (slot * 8) + 4) = 0x6E006E;
    } while (slot != 0);
}
