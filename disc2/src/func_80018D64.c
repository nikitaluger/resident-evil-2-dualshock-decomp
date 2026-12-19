/* identical to func_80018D64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008D148(s32 arg0);

s16 func_80018D64(s16 rxz, s16 ry) {
    u32 Pos_side;
    s32 x;
    s32 y;
    s32 z;
    s16 rot;
    u32 Neg_rot;

    if (((s32)rxz & 0x80000000U) != 0) {
        Pos_side = 0;
    } else {
        Pos_side = 1;
    }
    rot = Pos_side << 0xB | 0x400;
    y = -(s32)ry;
    if (y != 0) {
        x = (s32)rxz << 0xC;
        z = x / y;
        z = func_8008D148(z);
        rot = (s16)z;
        if (y < 0) {
            Neg_rot = -rot;
            rot = Neg_rot;
        }
    }
    return rot;
}
