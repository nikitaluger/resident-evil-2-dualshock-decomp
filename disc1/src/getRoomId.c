/* Returns the absolute room ID for a stage's room number by adding the stage's room-ID base offset to the room number. */ s32 getRoomId(s32 stageNo, s32 roomNo) {
    s32 baseRoomId;

    switch (stageNo) {
        case 0:
            baseRoomId = 0;
            break;
        case 1:
            baseRoomId = 0x1E;
            break;
        case 2:
            baseRoomId = 0x3A;
            break;
        case 3:
            baseRoomId = 0x48;
            break;
        case 4:
            baseRoomId = 0x59;
            break;
        case 5:
            baseRoomId = 0x63;
            break;
        case 6:
            baseRoomId = 0x7B;
            break;
    }
    return baseRoomId + roomNo;
}
