/* identical to func_8006E7F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32 arg0, u32 arg1);
extern u8 D_800CFCB6;
extern s16 D_800D47DA;
extern u8 D_800D4DB8;
typedef struct GStruct { s32 Status_flg; u8 pad04[0x4C78]; char Common_flg[0x100]; } GStruct;
extern GStruct D_800CFB90;
s32 func_8006E7A8(u32 arg0, u32 room) {
    u32 floor_no;
    floor_no = D_800CFCB6;
    switch (arg0) {
    case 0:
        if (room == 0x11 || room == 0x17 || (room == 0x12 && floor_no == 3)) {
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
            if (floor_no == 4) {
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
        if (room == 0 && floor_no >= 4) {
            return 7;
        }
        if (room == 1 && floor_no >= 4) {
            return 7;
        }
        if (room == 3 && floor_no >= 4) {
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
        if ((D_800CFB90.Status_flg & 0x40000000) && room == 3) {
            if (func_80077318((s32)D_800CFB90.Common_flg, 98)) {
                return 10;
            }
            return 11;
        }
        if (room == 5) {
            if (D_800CFB90.Status_flg & 0x40000000) {
                if (func_80077318((s32)D_800CFB90.Common_flg, 190)) {
                    return 13;
                }
            } else if (func_80077318((s32)D_800CFB90.Common_flg, 190)) {
                return 16;
            }
            if (func_80077318((s32)D_800CFB90.Common_flg, 99)) {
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
            if (D_800D47DA == 0x602) {
                return 13;
            }
            return 16;
        }
        if (room == 3 && floor_no < 3) {
            return 14;
        }
        if (room == 14 && D_800D4DB8 == 1) {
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
        if (func_80077318((s32)D_800CFB90.Common_flg, 137)) {
            return 19;
        }
        return 18;
    default:
        return 0;
    }
}
