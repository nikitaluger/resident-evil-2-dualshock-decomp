extern s32 Hit_ck_point4(s32 *, void *);
extern s32 isPointInBoxXZ(s32 *, void *);
extern u8 nSceAot[];

/**
 * Returns the water height at a point, or 0 when there is none. It walks the SCA entries, keeps only
 * water entries, and tests the point against either the four-corner quad (Hit_ck_point4) or the
 * bounding box (isPointInBoxXZ); a hit returns the entry's height.
 */
s16 scaCheckWaterHeight(s32 arg0, s32 arg1) {
    s32 point[4];
    u16 work[16];
    u32 count;
    u8 entryCount;
    void **pAot;
    u8 *aot;

    point[0] = arg0;
    point[1] = 0;
    point[2] = arg1;
    entryCount = nSceAot[0];
    count = 0;
    if (entryCount != 0) {
        pAot = (void **) ((u8 *) nSceAot - 0x5CD8);
        do {
            aot = (u8 *) *pAot;
            pAot++;
            if (aot == NULL) {
                continue;
            }
            do { count++; } while (0);
            if (aot[0] != 7) {
                continue;
            }
            if (aot[1] & 0x80) {
                work[2] = *(u16 *) (aot + 4);
                work[3] = *(u16 *) (aot + 6);
                work[4] = *(u16 *) (aot + 8);
                work[5] = *(u16 *) (aot + 0xA);
                work[6] = *(u16 *) (aot + 0xC);
                work[7] = *(u16 *) (aot + 0xE);
                work[8] = *(u16 *) (aot + 0x10);
                work[9] = *(u16 *) (aot + 0x12);
                if (Hit_ck_point4(point, work) != 0) {
                    return *(s16 *) (aot + 0x14);
                }
            } else {
                if (isPointInBoxXZ(point, aot + 4) != 0) {
                    return *(s16 *) (aot + 0xC);
                }
            }
        } while (count < entryCount);
    }
    return 0;
}
