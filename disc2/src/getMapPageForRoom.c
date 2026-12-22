/* identical to func_8006E7F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 checkBitFlag(s32 arg0, u32 arg1);
extern u8 gCurrentFloorNo;
extern s16 gOldRoomId;
extern u8 g_savedCutNo;
typedef struct GStruct { s32 Status_flg; u8 pad04[0x4C78]; char Common_flg[0x100]; } GStruct;
extern GStruct gGameStatusFlag;
/**
 * Returns the map page index for the given stage and room, taking floor, scenario flags, and key-item
 * progression into account.
 */
s32 getMapPageForRoom(u32 arg0, u32 room) {
    u32 floorNo;
    floorNo = gCurrentFloorNo;
    switch (arg0) {
    case 0:
        if (room == 0x11 || room == 0x17 || (room == 0x12 && floorNo == 3)) {
            return 4;
        }
        if (room < 4) {
            return 0;
        }
        if (room < 8) {
            return 1;
        }
        if (room < 0x16) {
            return 3;
        }
        if (room == 0x16) {
            if (floorNo == 4) {
                return 3;
            }
            return 2;
        }
        return 0;
    case 1:
        if (room == 0x1B) {
            return 3;
        }
        if (room >= 0x11) {
            return 5;
        }
        return 2;
    case 2:
        if (room < 2 || room == 8) {
            return 5;
        }
        return 6;
    case 3:
        if (room == 0 && floorNo >= 4) {
            return 7;
        }
        if (room == 1 && floorNo >= 4) {
            return 7;
        }
        if (room == 3 && floorNo >= 4) {
            return 7;
        }
        if (room == 11 || room == 2 || room == 9) {
            return 7;
        }
        return 8;
    case 4:
        if (room < 3 || room == 8) {
            return 9;
        }
        if ((gGameStatusFlag.Status_flg & 0x40000000) && room == 3) {
            if (checkBitFlag((s32)gGameStatusFlag.Common_flg, 98)) {
                return 10;
            }
            return 11;
        }
        if (room == 5) {
            if (gGameStatusFlag.Status_flg & 0x40000000) {
                if (checkBitFlag((s32)gGameStatusFlag.Common_flg, 190)) {
                    return 13;
                }
            } else if (checkBitFlag((s32)gGameStatusFlag.Common_flg, 190)) {
                return 16;
            }
            if (checkBitFlag((s32)gGameStatusFlag.Common_flg, 99)) {
                return 12;
            }
        }
        if (room > 5) {
            if (room == 9) {
                return 12;
            }
            return 11;
        }
        return 10;
    case 5:
        if (room == 1) {
            if (gOldRoomId == 0x602) {
                return 13;
            }
            return 16;
        }
        if (room == 3 && floorNo < 3) {
            return 14;
        }
        if (room == 14 && g_savedCutNo == 1) {
            return 17;
        }
        if (room < 5) {
            return 13;
        }
        if (room == 5) {
            return 15;
        }
        if (room < 0x12) {
            return 16;
        }
        return 17;
    case 6:
        if (checkBitFlag((s32)gGameStatusFlag.Common_flg, 137)) {
            return 19;
        }
        return 18;
    default:
        return 0;
    }
}
