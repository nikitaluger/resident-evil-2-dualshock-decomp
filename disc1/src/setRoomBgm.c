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
s32 SsSeqFadeOutWrapper();
extern char D_800A80B0[];
extern s32 gSystemFlg[];
extern s16 D_800D481C;
extern s16 D_800D481E;
extern u8 D_800D75C0[];
extern s8 D_800D75C1;
extern s8 D_800D75C2;
extern u16 D_800D75C4;
extern u8 D_800D75C8;
extern s8 D_800D75C9;
extern s8 D_800D75CA;
extern u8 D_800D75D0;
extern s8 D_800D75D1;
extern s8 D_800D75D2;
extern u8 D_800D7856;
extern u8 D_800D7857;
extern u8 D_800DBB70;
extern void *D_800DFD64;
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
        entryPtr = (*(D_800A80B0 + D_800D481C) * 2) + (named_sum = (s32)gSystemFlg + 0x4B5C);
        D_800DFD64 = entryPtr;
        bgmEntry = entryPtr + (D_800D481E * 2);
        D_800DFD64 = bgmEntry;
        mainId = M2C_FIELD(bgmEntry, u8 *, 0);
        subId = M2C_FIELD(bgmEntry, u8 *, 1);
        if (D_800DBB70 != 0) {
            do {
                TaskSleep(1);
            } while (D_800DBB70 != 0);
        }
        if ((mainId & 0x3F) != (D_800D7856 & 0x3F)) {
            mainChanged = 1;
            if ((Snd_bgm_main_set() << 0x18) != 0) {
                (*(u8 *)&D_800D75C1) = 0xFF;
            } else {
                (*(u8 *)&D_800D75C1) = (s8) (mainId >> 6);
            }
        } else {
            mainChanged = 0;
            if ((mainId >> 6) != 0) {
                if ((D_800D75C0[0] != 0) && (D_800D75C0[0] != 0xFF)) {
                    SsSeqFadeOutWrapper(D_800D75C2, 0x7F, 0x5A);
                    D_800D75C0[0] = 0xF;
                }
            } else if (D_800D75C0[0] == 2) {
                if (D_800D75C2 >= 0) {
                    SsSeqPlay((s16) D_800D75C2, 0, 1);
                    volume = (D_800D75C4 * gVolumeBgm) / 100;
                    SsSeqSetVol((s16) D_800D75C2, volume, volume);
                }
                (*(u8 *)&D_800D75C1) = 0;
            }
        }
        if (((subId & 0x3F) != (D_800D7857 & 0x3F)) || (mainChanged == 1)) {
            if ((Snd_bgm_sub_set() << 0x18) != 0) {
                (*(u8 *)&D_800D75C9) = 0xFF;
                (*(u8 *)&D_800D75D1) = 0xFF;
            } else {
                subIdWord = subId & 0xFFFF;
                (*(u8 *)&D_800D75C9) = (subIdWord >> 6) & 1;
                __repair_narrow_0 = (s8) (subIdWord >> 7);
                (*(u8 *)&D_800D75D1) = __repair_narrow_0;
            }
        } else {
            if ((subId >> 6) & 1) {
                if (D_800D75C8 != 0) {
                    SsSeqFadeOutWrapper(D_800D75CA, 0x7F, 0x5A);
                }
            }
            subFadeFlag = subId >> 7;
            if ((subFadeFlag != 0) && (D_800D75D0 != 0)) {
                SsSeqFadeOutWrapper(D_800D75D2, 0x7F, 0x5A);
            }
        }
        { typedef struct { s8 a; s8 b; } P2; *(P2 *)&D_800D7856 = *(P2 *)D_800DFD64; }
    }
}
