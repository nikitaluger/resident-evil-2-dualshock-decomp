typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x34];
    unsigned short *pFloor;
} ROOM;

extern ROOM *gCurrentRoom;

/**
 * SCD command that sets or clears bit 0x80 of the first halfword of a 12-byte floor record: Data[1]
 * selects the floor and Data[2]==1 clears the bit, any other value sets it. The script data pointer
 * then advances past the 3-byte command and the function returns 1 (script still running).
 */
int execSceFloorFlag(SCE_TASK *pSce) {
    unsigned short *pFloorEntry;
    unsigned int floorIndex;

    pFloorEntry = gCurrentRoom->pFloor;
    floorIndex = pSce->Data[1];
    if (floorIndex < *pFloorEntry) {
        pFloorEntry = (unsigned short *) (-(-((unsigned int) pFloorEntry + floorIndex * 12) - 12));
        if (pSce->Data[2] == 1) {
            *pFloorEntry &= ~0x80;
        } else {
            *pFloorEntry |= 0x80;
        }
    }
    pSce->Data += 3;
    return 1;
}
