/* identical to markCurrentRoomOnMap in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gStageNo;
extern s16 gRoomNo[];
void setBitFlag(s32 arg0, u32 arg1);
s32 getMapPageForRoom(s16 arg0, s16 arg1);

/**
 * Marks the current room as visited on the map by setting stage/room and map-page bits in the save
 * flag tables.
 */
void markCurrentRoomOnMap(void) {
    register u32 flag;
    register s16 *pRoomNo;

    flag = 0;
    switch (gStageNo) {
    case 0:
        break;
    case 1:
        flag = 0x1E;
        break;
    case 2:
        flag = 0x3A;
        break;
    case 3:
        flag = 0x48;
        break;
    case 4:
        flag = 0x59;
        break;
    case 5:
        flag = 99;
        break;
    case 6:
        flag = 0x7B;
        break;
    }
    pRoomNo = &gRoomNo[0];
    flag += *pRoomNo;
    setBitFlag((s32)pRoomNo + 0xEE, flag);
    flag = getMapPageForRoom(gStageNo, *pRoomNo);
    setBitFlag((s32)pRoomNo + 0xEA, flag);
}
