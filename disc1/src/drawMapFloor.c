s32 isEventFlagSet();
s32 addPrimToList();
extern u8 gMapRoomTable[];
extern u8 D_800A9B1D[];
extern u8 D_800A9B1E[];
extern u8 gCbufId[];
extern s32 gGameStatusFlags;
extern char gMapObtainedFlags[];
extern u8 gStatusMapNo[];
extern u8 gStatusBlinkSw;
extern char D_800D6BC0[];

/**
 * Draws the floor-plan markers on the map screen: walks the map entry table backwards, colours each
 * 0x28-byte sprite primitive grey or bright, and links it into the ordering table when its room event
 * flags and the current status bits say it is visible. Finally it adds the map graphic for the current
 * frame buffer.
 */
void drawMapFloor(void) {
    void *sprite;
    void *ot;
    u32 roomIdx;
    u32 tableIdx;
    u8 *pCbufId;

    ot = (void *) ((u8 *) gCbufId - 0x23E8 + (gCbufId[0] << 5));
    sprite = (void *) 0x8019C000;
    roomIdx = 0xE;
    if (gCbufId[0] != 0) {
        sprite = (void *) 0x8019C014;
    }
    pCbufId = gCbufId;
    do {
        roomIdx--;
        if (gStatusBlinkSw != 0) {
            *(u8 *) ((s8 *) sprite + 4) = 0x80;
            *(u8 *) ((s8 *) sprite + 5) = 0x80;
            *(u8 *) ((s8 *) sprite + 6) = 0x80;
        } else {
            *(u8 *) ((s8 *) sprite + 4) = 0x50;
            *(u8 *) ((s8 *) sprite + 5) = 0x50;
            *(u8 *) ((s8 *) sprite + 6) = 0x50;
        }
        if (isEventFlagSet((s32) &gMapObtainedFlags, (u32) gStatusMapNo[0]) != 0) {
            tableIdx = roomIdx * 8;
            if ((D_800A9B1D[tableIdx] == gStatusMapNo[0]) && (isEventFlagSet((s32) (gMapObtainedFlags + 0x110), (u32) gMapRoomTable[tableIdx]) == 0)) {
                if ((gGameStatusFlags & 0x40000000) == 0) {
                    if ((D_800A9B1E[tableIdx] & 0x40) == 0) {
                        addPrimToList(ot, sprite);
                    }
                } else {
                    if (((s32) gGameStatusFlags < 0) && ((D_800A9B1E[tableIdx] & 0x40) != 0)) {
                        goto next_row;
                    }
                    if ((D_800A9B1E[tableIdx] & 0x80) == 0) {
                        addPrimToList(ot, sprite);
                    }
                }
            }
        }
next_row:
        sprite += 0x28;
    } while (roomIdx != 0);
    addPrimToList(ot, pCbufId[0] * 0xC + D_800D6BC0);
}
