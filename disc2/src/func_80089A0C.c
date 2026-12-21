/* identical to func_80089A54 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u8 *ConvertFrameCountToBcdTime(s32 arg0, u8 *arg1);
extern s32 gMovieTimeBcd;
extern s32 gMovieFrameCount;
extern s32 D_800D4C24;
s32 func_80087364(s32 *arg0);

s32 func_80089A0C(u8 *arg0) {
    if (D_800D4C24 != 0) {
        return -1;
    }
    ConvertFrameCountToBcdTime(func_80087364(&gMovieTimeBcd) + 1, arg0);
    return gMovieFrameCount;
}
