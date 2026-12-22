s32 isEventFlagSet(s32 arg0, u32 arg1);
extern u8 gFloorNo;
extern s16 gRoomNoOld;
extern u8 gPendingCutNo;
typedef struct GStruct { s32 Status_flg; u8 pad04[0x4C78]; char Common_flg[0x100]; } GStruct;
extern GStruct gGameStatusFlags;

/**
 * Selects the BGM track ID for the current stage and room based on floor,
 * scenario flags, and story events.
 */
s32 getRoomBgmId(u32 stage, u32 roomNo) {
    u32 floorNo;
    floorNo = gFloorNo;
    switch (stage) {
    case 0:
        if (roomNo == 0x11 || roomNo == 0x17 || (roomNo == 0x12 && floorNo == 3)) {
            return 4;
        }
        if (roomNo < 4) {
            return 0;
        }
        if (roomNo < 8) {
            return 1;
        }
        if (roomNo < 0x16) {
            return 3;
        }
        if (roomNo == 0x16) {
            if (floorNo == 4) {
                return 3;
            }
            return 2;
        }
        return 0;
    case 1:
        if (roomNo == 0x1B) {
            return 3;
        }
        if (roomNo >= 0x11) {
            return 5;
        }
        return 2;
    case 2:
        if (roomNo < 2 || roomNo == 8) {
            return 5;
        }
        return 6;
    case 3:
        if (roomNo == 0 && floorNo >= 4) {
            return 7;
        }
        if (roomNo == 1 && floorNo >= 4) {
            return 7;
        }
        if (roomNo == 3 && floorNo >= 4) {
            return 7;
        }
        if (roomNo == 11 || roomNo == 2 || roomNo == 9) {
            return 7;
        }
        return 8;
    case 4:
        if (roomNo < 3 || roomNo == 8) {
            return 9;
        }
        if ((gGameStatusFlags.Status_flg & 0x40000000) && roomNo == 3) {
            if (isEventFlagSet((s32)gGameStatusFlags.Common_flg, 98)) {
                return 10;
            }
            return 11;
        }
        if (roomNo == 5) {
            if (gGameStatusFlags.Status_flg & 0x40000000) {
                if (isEventFlagSet((s32)gGameStatusFlags.Common_flg, 190)) {
                    return 13;
                }
            } else if (isEventFlagSet((s32)gGameStatusFlags.Common_flg, 190)) {
                return 16;
            }
            if (isEventFlagSet((s32)gGameStatusFlags.Common_flg, 99)) {
                return 12;
            }
        }
        if (roomNo > 5) {
            if (roomNo == 9) {
                return 12;
            }
            return 11;
        }
        return 10;
    case 5:
        if (roomNo == 1) {
            if (gRoomNoOld == 0x602) {
                return 13;
            }
            return 16;
        }
        if (roomNo == 3 && floorNo < 3) {
            return 14;
        }
        if (roomNo == 14 && gPendingCutNo == 1) {
            return 17;
        }
        if (roomNo < 5) {
            return 13;
        }
        if (roomNo == 5) {
            return 15;
        }
        if (roomNo < 0x12) {
            return 16;
        }
        return 17;
    case 6:
        if (isEventFlagSet((s32)gGameStatusFlags.Common_flg, 137)) {
            return 19;
        }
        return 18;
    default:
        return 0;
    }
}
