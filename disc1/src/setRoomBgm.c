/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

void SsSeqPlay();
void SsSeqSetVol();
s32 TaskSleep();
s32 Snd_bgm_main_set();
s32 Snd_bgm_sub_set();
s32 fadeOutSeqChannelVol();
extern char Stage_bgm_ofs[];
extern s32 gSystemFlg[];
extern s16 Save_stage_no;
extern s16 Room_no;
extern u8 gBgmChannel[];
extern s8 gBgmCtrl;
extern s8 gBgmSeqId;
extern u16 gBgmChannelVolume;
extern u8 Seq1_flg;
extern s8 Seq1_ctrl;
extern s8 Seq1_no;
extern u8 Seq2_flg;
extern s8 Seq2_ctrl;
extern s8 Seq2_no;
extern u8 Cur_bgm_no;
extern u8 Cur_sub_bgm_no;
extern u8 gBgmFadeActive;
extern void *pBgm;
extern u8 gVolumeBgm;

/**
 * Selects and applies room BGM main/sub sequence settings from the room BGM table. Starts, fades out,
 * or restores main/sub BGM voices based on the requested IDs and current playback state.
 */
void setRoomBgm(void) {
    s8 __repair_narrow_0;
    int named_sum;
    s16 volume;
    s32 mainChanged;
    u32 subIdWord;
    u32 subFadeFlag;
    u8 mainId;
    u16 subId;
    s32 temp_fin0;
    s32 temp_fin1;
    void *entryPtr;
    void *bgmEntry;

    if (!(gSystemFlg[0] & 0x2000)) {
        entryPtr = (*(Stage_bgm_ofs + Save_stage_no) * 2) + (named_sum = (s32)gSystemFlg + 0x4B5C);
        pBgm = entryPtr;
        bgmEntry = entryPtr + (Room_no * 2);
        pBgm = bgmEntry;
        mainId = M2C_FIELD(bgmEntry, u8 *, 0);
        subId = M2C_FIELD(bgmEntry, u8 *, 1);
        if (gBgmFadeActive != 0) {
            do {
                TaskSleep(1);
            } while (gBgmFadeActive != 0);
        }
        if ((mainId & 0x3F) != (Cur_bgm_no & 0x3F)) {
            mainChanged = 1;
            if ((Snd_bgm_main_set() << 0x18) != 0) {
                (*(u8 *)&gBgmCtrl) = 0xFF;
            } else {
                (*(u8 *)&gBgmCtrl) = (s8) (mainId >> 6);
            }
        } else {
            mainChanged = 0;
            if ((mainId >> 6) != 0) {
                if ((gBgmChannel[0] != 0) && (gBgmChannel[0] != 0xFF)) {
                    fadeOutSeqChannelVol(gBgmSeqId, 0x7F, 0x5A);
                    gBgmChannel[0] = 0xF;
                }
            } else if (gBgmChannel[0] == 2) {
                if (gBgmSeqId >= 0) {
                    SsSeqPlay((s16) gBgmSeqId, 0, 1);
                    volume = (gBgmChannelVolume * gVolumeBgm) / 100;
                    SsSeqSetVol((s16) gBgmSeqId, volume, volume);
                }
                (*(u8 *)&gBgmCtrl) = 0;
            }
        }
        if (((subId & 0x3F) != (Cur_sub_bgm_no & 0x3F)) || (mainChanged == 1)) {
            if ((Snd_bgm_sub_set() << 0x18) != 0) {
                (*(u8 *)&Seq1_ctrl) = 0xFF;
                (*(u8 *)&Seq2_ctrl) = 0xFF;
            } else {
                subIdWord = subId & 0xFFFF;
                (*(u8 *)&Seq1_ctrl) = (subIdWord >> 6) & 1;
                __repair_narrow_0 = (s8) (subIdWord >> 7);
                (*(u8 *)&Seq2_ctrl) = __repair_narrow_0;
            }
        } else {
            if ((subId >> 6) & 1) {
                if (Seq1_flg != 0) {
                    fadeOutSeqChannelVol(Seq1_no, 0x7F, 0x5A);
                }
            }
            subFadeFlag = subId >> 7;
            if ((subFadeFlag != 0) && (Seq2_flg != 0)) {
                fadeOutSeqChannelVol(Seq2_no, 0x7F, 0x5A);
            }
        }
        { typedef struct { s8 a; s8 b; } P2; *(P2 *)&Cur_bgm_no = *(P2 *)pBgm; }
    }
}
