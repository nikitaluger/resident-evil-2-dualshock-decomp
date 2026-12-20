extern s32 D_800C3D70;
extern s32 D_800C3D74;
extern s32 D_800D4C6C;
s32 cdBcdPosToInt(s32 *arg0);

s32 func_80089A54(u8 *arg0) {
    if (D_800D4C6C != 0) {
        return -1;
    }
    cdIntToBcdPos(cdBcdPosToInt(&D_800C3D70) + 1, arg0);
    return D_800C3D74;
}
