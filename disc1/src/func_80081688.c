extern u8 gSvSregDirty[];
extern u8 gSregBuffer[];
extern u8 D_800DCCB2[];

s16 func_80081688(s16 voice, s16 voll, s16 volr) {
    s16 l;
    s16 r;

    if (voice >= 0 && voice < 0x18) {
        l = voll * 0x81;
        r = volr * 0x81;
        *(s16 *)((gSregBuffer + 0x2) + voice * 0x10) = r;
        *(s16 *)(gSregBuffer + voice * 0x10) = l;
        gSvSregDirty[voice] |= 3;
        return 0;
    }
    return -1;
}
