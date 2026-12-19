/**
 * Converts a map number and room number into the compact room index used by the map screen, applying
 * each map's irregular room numbering (some rooms are merged, skipped or remapped). Returns 0 for
 * unknown maps.
 */
u32 mapRoomToIndex(u32 mapNo, u32 room) {
    switch (mapNo) {
    case 0:
        if (room > 0x17) {
            return room - 0x14;
        }
        return room;
    case 2:
        if (room == 0x16) {
            return 0x11;
        }
        return room;
    case 3:
        if (room == 0x1B) {
            return 0xE;
        }
        if (room > 0x11) {
            room--;
        }
        return room - 8;
    case 4:
        if (room == 0x17) {
            room = 0x10;
        }
        return room - 0x10;
    case 5:
        if (room == 8) {
            goto ret_two;
        }
        if (room > 0x18) {
            return room - 0x10;
        }
        if (room < 0x11) {
            return room;
        }
        return room - 0xE;
    case 6:
        if (room > 8) {
            return room - 3;
        }
        return room - 2;
    case 7:
        if (room == 9) {
            return 4;
        }
        if (room == 0xB) {
            return 5;
        }
        return room;
    case 8:
        if (room >= 2) {
            goto case8_ranges;
        }
    case 0xD:
    case 0x12:
    ret_room:
        return room;
    case8_ranges:
        if (room < 6) {
            return room - 1;
        }
        if (room < 9) {
            return room - 2;
        }
        if (room < 0xB) {
            return room - 3;
        }
        if (room > 0x10) {
            goto ret_room;
        }
    case 1:
        return room - 4;
    case 9:
        if (room == 8) {
            return 3;
        }
        return room;
    case 10:
        return room - 3;
    case 0xB:
        if (room != 3) {
            return room - 5;
        }
        return 0;
    case 0xC:
        return room != 9;
    case 0x10:
        if (room == 5) {
            return 0xC;
        }
        if (room == 1) {
            return 0xB;
        }
        if (room != 0x11) {
            return room - 6;
        }
    ret_two:
        return 2;
    case 0x11:
        if (room == 0xE) {
            return 6;
        }
        return room - 0x12;
    case 0x13:
        return room != 3;
    default:
        return 0;
    }
}
