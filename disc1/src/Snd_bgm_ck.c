#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void Snd_bgm_fade();
s32 TaskSleep();
s32 fadeOutSeqChannelVol();
s32 SsIsEos();
extern char Stage_bgm_ofs[];
extern u8 gSystemFlg[];
extern s16 Save_stage_no;
extern s16 Room_no;
extern u8 Seq1_flg[];
extern s8 Seq1_no;
extern u8 Seq2_flg[];
extern s8 Seq2_no;
extern u8 Cur_bgm_no;
extern u8 Cur_sub_bgm_no;
extern void * volatile pBgm;

/**
 * Checks the BGM assigned to the current stage and room against the BGM ids that are already selected.
 * If the main BGM differs it fades all BGM out and returns; if only the sub BGM differs it fades the
 * two sub sequences and marks them stopped. Finally it waits 90 frames.
 */
void Snd_bgm_ck(void) {
    s32 sleepFrames;
    s32 *sysFlg;
    s32 bgmTable;
    void *pRoomBgm;
    void *stageBgm;
    u8 *pSeq1;
    u8 *pSeq2;

    sysFlg = gSystemFlg;
    if (!(*sysFlg & 0x2000)) {
        bgmTable = (s32) sysFlg + 0x4B5C;
        stageBgm = (*(Stage_bgm_ofs + Save_stage_no) * 2) + bgmTable;
        pRoomBgm = stageBgm + (Room_no * 2);
        pBgm = stageBgm;
        pBgm = pRoomBgm;
        if ((M2C_FIELD(pRoomBgm, u8 *, 0) & 0x3F) != (Cur_bgm_no & 0x3F)) {
            Snd_bgm_fade(0x5AU, 0x16);
            return;
        }
        if ((M2C_FIELD(pRoomBgm, u8 *, 1) & 0x3F) != (Cur_sub_bgm_no & 0x3F)) {
            pSeq1 = Seq1_flg;
            if ((*pSeq1 == 1) && ((SsIsEos(Seq1_no, 0) << 0x10) != 0)) {
                fadeOutSeqChannelVol(Seq1_no, 0x7F, 0x5A);
                *pSeq1 = 0x32;
            }
            pSeq2 = Seq2_flg;
            if ((*pSeq2 == 1) && ((SsIsEos(Seq2_no, 0) << 0x10) != 0)) {
                fadeOutSeqChannelVol(Seq2_no, 0x7F, 0x5A);
                *pSeq2 = 0x32;
            }
        }
        sleepFrames = 0x5A;
        do {
            sleepFrames--;
            TaskSleep(1);
        } while (sleepFrames != 0);
    }
}
