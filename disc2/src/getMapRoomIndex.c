/* identical to func_8006EAE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Maps a map number and room number from the room list to the room's index inside that map's room
 * table, compressing unused room numbers. The map screen calls it to find the entry for the current
 * room.
 */
u32 getMapRoomIndex(u32 mapId, u32 roomId) {
    switch (mapId) {
    case 0:
        if (roomId > 0x17) {
            return roomId - 0x14;
        }
        return roomId;
    case 2:
        if (roomId == 0x16) {
            return 0x11;
        }
        return roomId;
    case 3:
        if (roomId == 0x1B) {
            return 0xE;
        }
        if (roomId > 0x11) {
            roomId--;
        }
        return roomId - 8;
    case 4:
        if (roomId == 0x17) {
            roomId = 0x10;
        }
        return roomId - 0x10;
    case 5:
        if (roomId == 8) {
            goto ret_two;
        }
        if (roomId > 0x18) {
            return roomId - 0x10;
        }
        if (roomId < 0x11) {
            return roomId;
        }
        return roomId - 0xE;
    case 6:
        if (roomId > 8) {
            return roomId - 3;
        }
        return roomId - 2;
    case 7:
        if (roomId == 9) {
            return 4;
        }
        if (roomId == 0xB) {
            return 5;
        }
        return roomId;
    case 8:
        if (roomId >= 2) {
            goto case8_ranges;
        }
    case 0xD:
    case 0x12:
    ret_room:
        return roomId;
    case8_ranges:
        if (roomId < 6) {
            return roomId - 1;
        }
        if (roomId < 9) {
            return roomId - 2;
        }
        if (roomId < 0xB) {
            return roomId - 3;
        }
        if (roomId > 0x10) {
            goto ret_room;
        }
    case 1:
        return roomId - 4;
    case 9:
        if (roomId == 8) {
            return 3;
        }
        return roomId;
    case 10:
        return roomId - 3;
    case 0xB:
        if (roomId != 3) {
            return roomId - 5;
        }
        return 0;
    case 0xC:
        return roomId != 9;
    case 0x10:
        if (roomId == 5) {
            return 0xC;
        }
        if (roomId == 1) {
            return 0xB;
        }
        if (roomId != 0x11) {
            return roomId - 6;
        }
    ret_two:
        return 2;
    case 0x11:
        if (roomId == 0xE) {
            return 6;
        }
        return roomId - 0x12;
    case 0x13:
        return roomId != 3;
    default:
        return 0;
    }
}
