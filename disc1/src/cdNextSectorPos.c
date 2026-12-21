extern s32 StHeaderLoc;
extern s32 StHeaderSize;
extern s32 gCdSectorMode;
s32 cdBcdPosToFrame(s32 *bcdPos);

/**
 * Writes the BCD CD position of the sector after the one recorded in the CD file
 * header into bcdPos, and returns the header's data size. Returns -1 while a
 * sector transfer is in progress (gCdSectorMode != 0).
 */
s32 cdNextSectorPos(u8 *bcdPos) {
    if (gCdSectorMode != 0) {
        return -1;
    }
    cdIntToBcdPos(cdBcdPosToFrame(&StHeaderLoc) + 1, bcdPos);
    return StHeaderSize;
}
