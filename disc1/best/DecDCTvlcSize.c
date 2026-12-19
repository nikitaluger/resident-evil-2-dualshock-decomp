extern s32 D_80094FD0;

s32 DecDCTvlcSize(s32 arg0) {
    s32 *p = &D_80094FD0;
    s32 old = *p;

    if (arg0 - 1 <= 0) {
        *p = 0xFFFFFF;
        return old;
    }
    *p = arg0 * 2;
    return old;
}
