extern s32 D_800D7658;
extern s16 gSvCurVoice;
void func_80083690(s32 arg0);

s16 func_8008064C(s16 voice) {
    if (D_800D7658 == 1) {
        return -1;
    }
    D_800D7658 = 1;
    if (voice >= 0 && voice < 0x18) {
        gSvCurVoice = voice;
        func_80083690(0);
        D_800D7658 = 0;
        return 0;
    }
    D_800D7658 = 0;
    return -1;
}
