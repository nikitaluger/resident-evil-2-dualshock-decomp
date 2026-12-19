/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void SsSeqReplayWrapper(s16); /* matched callee */
extern s32 gSystemFlg;
extern s8 D_800D75C0;
extern u8 D_800D75C1;
extern s8 D_800D75C2;
extern s8 D_800D75C8;
extern u8 D_800D75C9;
extern s8 D_800D75CA;
extern s8 D_800D75D0;
extern u8 D_800D75D1;
extern s8 D_800D75D2;

void Snd_bgm_play_ck(void) {
    if (!(gSystemFlg & 0x2000)) {
        if ((D_800D75C1 != 0xFF) && (D_800D75C1 == 0) && (D_800D75C2 >= 0)) {
            SsSeqReplayWrapper((s16) D_800D75C2);
            D_800D75C0 = 1;
        }
        if ((D_800D75C9 != 0xFF) && (D_800D75C9 == 0) && (D_800D75CA >= 0)) {
            SsSeqReplayWrapper((s16) D_800D75CA);
            D_800D75C8 = 1;
        }
        if ((D_800D75D1 != 0xFF) && (D_800D75D1 == 0) && (D_800D75D2 >= 0)) {
            SsSeqReplayWrapper((s16) D_800D75D2);
            D_800D75D0 = 1;
        }
    }
}
