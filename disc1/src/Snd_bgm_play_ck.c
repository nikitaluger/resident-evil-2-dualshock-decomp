/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void SsSeqReplayWrapper(s16); /* matched callee */
extern s32 gSystemFlg;
extern s8 gBgmChannel;
extern u8 gBgmCtrl;
extern s8 gBgmSeqId;
extern s8 Seq1_flg;
extern u8 Seq1_ctrl;
extern s8 Seq1_no;
extern s8 Seq2_flg;
extern u8 Seq2_ctrl;
extern s8 Seq2_no;

/**
 * Polls the three BGM sequencer slots (main BGM, sub-BGM 1 and 2) and replays any slot whose control
 * byte requests play (0) and whose sequence id is valid, marking the slot flag once started. Called
 * from Room_set after the room BGM selection; does nothing in demo mode (gSystemFlg bit 0x2000).
 */
void Snd_bgm_play_ck(void) {
    if (!(gSystemFlg & 0x2000)) {
        if ((gBgmCtrl != 0xFF) && (gBgmCtrl == 0) && (gBgmSeqId >= 0)) {
            SsSeqReplayWrapper((s16) gBgmSeqId);
            gBgmChannel = 1;
        }
        if ((Seq1_ctrl != 0xFF) && (Seq1_ctrl == 0) && (Seq1_no >= 0)) {
            SsSeqReplayWrapper((s16) Seq1_no);
            Seq1_flg = 1;
        }
        if ((Seq2_ctrl != 0xFF) && (Seq2_ctrl == 0) && (Seq2_no >= 0)) {
            SsSeqReplayWrapper((s16) Seq2_no);
            Seq2_flg = 1;
        }
    }
}
