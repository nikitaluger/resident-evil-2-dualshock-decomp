extern u8 gSvSregDirty[];
extern u8 gSregBuffer[];
extern u8 D_800DCCB2[];

s16 func_8008156C(s16 voice, s16 voll, s16 volr) {
    if (voice >= 0 && voice < 0x18) {
        *(s16 *)((gSregBuffer + 0x2) + voice * 0x10) = volr;
        *(s16 *)(gSregBuffer + voice * 0x10) = voll;
        gSvSregDirty[voice] |= 3;
        return 0;
    }
    return -1;
}
