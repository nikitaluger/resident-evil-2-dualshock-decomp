/* identical to func_800534C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 stageRoomToIndex(s32 Stage_no, s32 Room_no) {
    s32 Base;

    switch (Stage_no) {
        case 0:
            Base = 0;
            break;
        case 1:
            Base = 0x1E;
            break;
        case 2:
            Base = 0x3A;
            break;
        case 3:
            Base = 0x48;
            break;
        case 4:
            Base = 0x59;
            break;
        case 5:
            Base = 0x63;
            break;
        case 6:
            Base = 0x7B;
            break;
    }
    return Base + Room_no;
}
