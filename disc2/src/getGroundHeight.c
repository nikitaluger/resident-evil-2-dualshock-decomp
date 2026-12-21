extern s32 CheckPointInVcutArea(s32 *, void *);
extern s32 checkPointInBox(s32 *, void *);
extern u8 gSceRegisteredPartCount[];

/**
 * Finds the floor height under a point (x, 0, z) by scanning the registered
 * SCA collision parts: for each part of type 7 it tests the point against the
 * part's VCUT quad area (when flag 0x80 is set) or its box, returning the
 * matching part's height, or 0 when no part contains the point.
 */
s16 getGroundHeight(s32 pointX, s32 pointZ) {
    s32 point[4];
    u16 vcutArea[16];
    u32 index;
    u8 partCount;
    void **ppPart;
    u8 *pPart;

    point[0] = pointX;
    point[1] = 0;
    point[2] = pointZ;
    partCount = gSceRegisteredPartCount[0];
    index = 0;
    if (partCount != 0) {
        /* the SCA part pointer table sits 0x5CD8 bytes before gSceRegisteredPartCount */
        ppPart = (void **) ((u8 *) gSceRegisteredPartCount - 0x5CD8);
        do {
            pPart = (u8 *) *ppPart;
            ppPart++;
            if (pPart == NULL) {
                continue;
            }
            do { index++; } while (0);
            if (pPart[0] != 7) {
                continue;
            }
            if (pPart[1] & 0x80) {
                vcutArea[2] = *(u16 *) (pPart + 4);
                vcutArea[3] = *(u16 *) (pPart + 6);
                vcutArea[4] = *(u16 *) (pPart + 8);
                vcutArea[5] = *(u16 *) (pPart + 0xA);
                vcutArea[6] = *(u16 *) (pPart + 0xC);
                vcutArea[7] = *(u16 *) (pPart + 0xE);
                vcutArea[8] = *(u16 *) (pPart + 0x10);
                vcutArea[9] = *(u16 *) (pPart + 0x12);
                if (CheckPointInVcutArea(point, vcutArea) != 0) {
                    return *(s16 *) (pPart + 0x14);
                }
            } else {
                if (checkPointInBox(point, pPart + 4) != 0) {
                    return *(s16 *) (pPart + 0xC);
                }
            }
        } while (index < partCount);
    }
    return 0;
}
