/* identical to func_8005A714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void bgmFadeSet();
s32 taskSleep();
s32 seqTrackFadeOut();
s32 isSeqTrackPlaying();
extern char gBgmTable[];
extern u8 gSysFlag[];
extern s16 gStageNo;
extern s16 gRoomNo;
extern u8 gSeqTrack1Active[];
extern s8 gSeqTrack1Id;
extern u8 gSeqTrack2Active[];
extern s8 gSeqTrack2Id;
extern u8 gBgmExpByte0;
extern u8 gBgmExpByte1;
extern void * volatile gBgmCtrl;

/* During a door transition, sets the BGM control pointer from gBgmTable indexed by row/col, optionally triggers sfx on two sound slots, then waits up to 90 frames via taskSleep */ void doorTransitionBgmWait(void) {
    s32 waitFrames;
    s32 *sysFlags;
    s32 bgmBase;
    void *bgmEntryPtr;
    void *bgmRowPtr;
    u8 *temp_c8;
    u8 *temp_d0;

    sysFlags = gSysFlag;
    if (!(*sysFlags & 0x2000)) {
        bgmBase = (s32) sysFlags + 0x4B5C;
        bgmRowPtr = (*(gBgmTable + gStageNo) * 2) + bgmBase;
        bgmEntryPtr = bgmRowPtr + (gRoomNo * 2);
        gBgmCtrl = bgmRowPtr;
        gBgmCtrl = bgmEntryPtr;
        if ((M2C_FIELD(bgmEntryPtr, u8 *, 0) & 0x3F) != (gBgmExpByte0 & 0x3F)) {
            bgmFadeSet(0x5AU, 0x16);
            return;
        }
        if ((M2C_FIELD(bgmEntryPtr, u8 *, 1) & 0x3F) != (gBgmExpByte1 & 0x3F)) {
            temp_c8 = gSeqTrack1Active;
            if ((*temp_c8 == 1) && ((isSeqTrackPlaying(gSeqTrack1Id, 0) << 0x10) != 0)) {
                seqTrackFadeOut(gSeqTrack1Id, 0x7F, 0x5A);
                *temp_c8 = 0x32;
            }
            temp_d0 = gSeqTrack2Active;
            if ((*temp_d0 == 1) && ((isSeqTrackPlaying(gSeqTrack2Id, 0) << 0x10) != 0)) {
                seqTrackFadeOut(gSeqTrack2Id, 0x7F, 0x5A);
                *temp_d0 = 0x32;
            }
        }
        waitFrames = 0x5A;
        do {
            waitFrames--;
            taskSleep(1);
        } while (waitFrames != 0);
    }
}
