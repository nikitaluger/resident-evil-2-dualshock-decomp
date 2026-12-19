extern s32 D_800C3D70;
extern s32 D_800C3D74;
extern s32 D_800D4C6C;
s32 func_800873AC(s32 *arg0);

s32 func_80089A54(u8 *arg0) {
    if (D_800D4C6C != 0) {
        return -1;
    }
    func_800872A8(func_800873AC(&D_800C3D70) + 1, arg0);
    return D_800C3D74;
}
