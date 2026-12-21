extern s16 Save_stage_no;
extern s16 Room_no[];
void setFlagBit(s32 arg0, u32 arg1);
s32 getRoomBgmId(s16 arg0, s16 arg1);

/**
 * Sets the current room's flags after a room change: builds the flag value from a stage-dependent base
 * plus the room number and stores it through setFlagBit, then stores the room's BGM id (getRoomBgmId)
 * into the neighbouring flag word. Room_no is the base of the room work area, so the two flag words
 * are reached as fixed offsets from it.
 */
void St_room_set(void) {
    register u32 roomFlag;
    register s16 *pRoomNo;

    roomFlag = 0;
    switch (Save_stage_no) {
    case 0:
        break;
    case 1:
        roomFlag = 0x1E;
        break;
    case 2:
        roomFlag = 0x3A;
        break;
    case 3:
        roomFlag = 0x48;
        break;
    case 4:
        roomFlag = 0x59;
        break;
    case 5:
        roomFlag = 99;
        break;
    case 6:
        roomFlag = 0x7B;
        break;
    }
    pRoomNo = &Room_no[0];
    roomFlag += *pRoomNo;
    setFlagBit((s32)pRoomNo + 0xEE, roomFlag);
    roomFlag = getRoomBgmId(Save_stage_no, *pRoomNo);
    setFlagBit((s32)pRoomNo + 0xEA, roomFlag);
}
