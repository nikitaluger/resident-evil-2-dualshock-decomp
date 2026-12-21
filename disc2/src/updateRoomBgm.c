/* identical to func_8005A444 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_8007CB10();
void func_8007EFD0();
s32 taskSleep();
s32 loadMainBgm();
s32 loadSubBgm();
s32 seqTrackFadeOut();
extern char gBgmTable[];
extern s32 gSysFlag[];
extern s16 gStageNo;
extern s16 gRoomNo;
extern u8 gSeqCounter[];
extern s8 gSeqReq0;
extern s8 gSeqTrack0Id;
extern u16 D_800D757C;
extern u8 gSeqTrack1Active;
extern s8 gSeqReq1;
extern s8 gSeqTrack1Id;
extern u8 gSeqTrack2Active;
extern s8 gSeqReq2;
extern s8 gSeqTrack2Id;
extern u8 gBgmExpByte0;
extern u8 gBgmExpByte1;
extern u8 gBgmFadeState;
extern void *gBgmCtrl;
extern u8 gBgmVolume;

/**
 * Selects and starts the room's main and sub BGM sequences from the room's sequence-table offsets. It
 * fades out any running BGM first, reloads a sequence when the requested ID changes, and otherwise
 * applies the pending play/volume changes before latching the new IDs.
 */
void updateRoomBgm(void) {
    s8 __repair_narrow_0;
    int named_sum;
    s16 vol;
    s32 mainChanged;
    u32 subBgmBits;
    u32 subSeqId;
    u8 mainBgmId;
    u16 subBgmId;
    s32 temp_fin0;
    s32 temp_fin1;
    void *bgmPtr;
    void *subBgmPtr;

    if (!(gSysFlag[0] & 0x2000)) {
        bgmPtr = (*(gBgmTable + gStageNo) * 2) + (named_sum = (s32)gSysFlag + 0x4B5C);
        gBgmCtrl = bgmPtr;
        subBgmPtr = bgmPtr + (gRoomNo * 2);
        gBgmCtrl = subBgmPtr;
        mainBgmId = M2C_FIELD(subBgmPtr, u8 *, 0);
        subBgmId = M2C_FIELD(subBgmPtr, u8 *, 1);
        if (gBgmFadeState != 0) {
            do {
                taskSleep(1);
            } while (gBgmFadeState != 0);
        }
        if ((mainBgmId & 0x3F) != (gBgmExpByte0 & 0x3F)) {
            mainChanged = 1;
            if ((loadMainBgm() << 0x18) != 0) {
                (*(u8 *)&gSeqReq0) = 0xFF;
            } else {
                (*(u8 *)&gSeqReq0) = (s8) (mainBgmId >> 6);
            }
        } else {
            mainChanged = 0;
            if ((mainBgmId >> 6) != 0) {
                if ((gSeqCounter[0] != 0) && (gSeqCounter[0] != 0xFF)) {
                    seqTrackFadeOut(gSeqTrack0Id, 0x7F, 0x5A);
                    gSeqCounter[0] = 0xF;
                }
            } else if (gSeqCounter[0] == 2) {
                if (gSeqTrack0Id >= 0) {
                    func_8007CB10((s16) gSeqTrack0Id, 0, 1);
                    vol = (D_800D757C * gBgmVolume) / 100;
                    func_8007EFD0((s16) gSeqTrack0Id, vol, vol);
                }
                (*(u8 *)&gSeqReq0) = 0;
            }
        }
        if (((subBgmId & 0x3F) != (gBgmExpByte1 & 0x3F)) || (mainChanged == 1)) {
            if ((loadSubBgm() << 0x18) != 0) {
                (*(u8 *)&gSeqReq1) = 0xFF;
                (*(u8 *)&gSeqReq2) = 0xFF;
            } else {
                subBgmBits = subBgmId & 0xFFFF;
                (*(u8 *)&gSeqReq1) = (subBgmBits >> 6) & 1;
                __repair_narrow_0 = (s8) (subBgmBits >> 7);
                (*(u8 *)&gSeqReq2) = __repair_narrow_0;
            }
        } else {
            if ((subBgmId >> 6) & 1) {
                if (gSeqTrack1Active != 0) {
                    seqTrackFadeOut(gSeqTrack1Id, 0x7F, 0x5A);
                }
            }
            subSeqId = subBgmId >> 7;
            if ((subSeqId != 0) && (gSeqTrack2Active != 0)) {
                seqTrackFadeOut(gSeqTrack2Id, 0x7F, 0x5A);
            }
        }
        { typedef struct { s8 a; s8 b; } P2; *(P2 *)&gBgmExpByte0 = *(P2 *)gBgmCtrl; }
    }
}
