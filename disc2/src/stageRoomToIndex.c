/* identical to func_800534C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Maps a stage number and room number to a global room index: each stage has a base index in the room
 * table (from the switch) and the room number is added to it. Used to look up rooms when a scene is
 * initialised.
 */
s32 stageRoomToIndex(s32 stageNo, s32 roomNo) {
    s32 roomBase;

    switch (stageNo) {
        case 0:
            roomBase = 0;
            break;
        case 1:
            roomBase = 0x1E;
            break;
        case 2:
            roomBase = 0x3A;
            break;
        case 3:
            roomBase = 0x48;
            break;
        case 4:
            roomBase = 0x59;
            break;
        case 5:
            roomBase = 0x63;
            break;
        case 6:
            roomBase = 0x7B;
            break;
    }
    return roomBase + roomNo;
}
