void mdecDmaSend(s32 *arg0, u32 arg1);
void mdecSetCtrlFlags(s32 *ctrl, s32 mode) {
    if (mode & 1) {
        *ctrl &= 0xF7FFFFFF;
    } else {
        *ctrl |= 0x08000000;
    }
    if (mode & 2) {
        *ctrl |= 0x02000000;
    } else {
        *ctrl &= 0xFDFFFFFF;
    }
    mdecDmaSend(ctrl, (u32)(u16)*ctrl);
}
