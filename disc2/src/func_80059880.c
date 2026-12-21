/* identical to func_800598A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gSeqCounter[];
extern u8 gBgmExpByte0;
extern u8 gBgmExpByte1;
extern s32 gMainVabBodySize;
extern s32 gRoomVabSize;

void func_80059880(void) {
    s32 k;

    gRoomVabSize = 0;
    gMainVabBodySize = 0;
    gBgmExpByte1 = 0xFF;
    gBgmExpByte0 = 0xFF;
    k = 3;
    do {
        k--;
        *(s32 *)(gSeqCounter + (k * 8)) = -0x100;
        *(s32 *)(gSeqCounter + (k * 8) + 4) = 0x6E006E;
    } while (k != 0);
}
