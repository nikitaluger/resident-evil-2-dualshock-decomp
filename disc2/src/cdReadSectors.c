s32 vblankTimer(s32 arg0);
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

s32 cdSync();
s32 cdStatus();
s32 taskSleep();
s32 vblankTimer();
s32 CdIssueCommand();
s32 cdFlushCommandQueue();
s32 cdIntToPos();
s32 cdSetReadyCallback();
s32 cdSetSyncCallback();
extern char gCdFileLocTable[];
extern char gDoorSectorLo[];
extern char gDoorSectorHi[];
extern char gCdFileLocSum[];
extern s32 D_8009A3C8;
extern s32 gCdReadTimeoutCnt;
extern char cdPollToggle[];
extern char gCd[];
extern char D_800D52BC[];
extern u8 D_800D52D7[];
extern s32 cdRingReadyCallback;
extern s32 cdRingSyncCallback;

/* CD ring control record: state byte f0, file number f1C, destination f30. */
typedef struct { u8 f0; u8 pad_1[0x2]; s8 f3; u8 pad_4[0x4]; u32 f8; u32 fC; u8 pad_10[0x4]; s32 f14; u16 f18; s16 f1A; s16 f1C; u8 f1E; s8 f1F; s32 f20; u8 pad_24[0x4]; s32 f28; u8 pad_2C[0x4]; u32 * f30; u8 pad_34[0x1]; s8 f35; s8 f36; } CdRingRec;

/**
 * Reads the sectors of a CD file into memory: looks the file up in the CD file
 * table, issues seek/read commands through the CD ring, waits for completion
 * (sleeping or spinning depending on waitMode) and retries on error or timeout.
 * Returns the number of bytes transferred, or the ring state on failure.
 */
u32 cdReadSectors(u32 fileNo, u32 *pDst, u32 waitMode, u8 *unused) {
    s8 *pCd = (s8 *)gCd;
    s32 ret;
    u32 oldMode;

    oldMode = waitMode;

retry:
    waitMode = oldMode;

    if (waitMode < 2) {
        ((CdRingRec *) pCd)->f1E = (u8)*(gCdFileLocSum + (fileNo << 3));
        ((CdRingRec *) pCd)->f8 = M2C_FIELD(gCdFileLocTable + (fileNo << 3), u32 *, 0);
        ((CdRingRec *) pCd)->f14 = (M2C_FIELD(gDoorSectorHi + (fileNo << 3), u8 *, 0) << 16) + M2C_FIELD(gDoorSectorLo + (fileNo << 3), u16 *, 0);
    } else {
        waitMode -= 2;
    }

    gCdReadTimeoutCnt = 0;

    ((CdRingRec *) pCd)->f0 = 1;
    ((CdRingRec *) pCd)->f3 = 1;
    ((CdRingRec *) pCd)->f1C = (s16)fileNo;
    ((CdRingRec *) pCd)->f30 = pDst;
    ((CdRingRec *) pCd)->f1A = 0;
    M2C_FIELD(pCd, s32 *, 0x10) = 0;
    ((CdRingRec *) pCd)->f35 = 0;
    ((CdRingRec *) pCd)->f20 = 0;
    ((CdRingRec *) pCd)->f1F = 0;
    ((CdRingRec *) pCd)->f36 = 0;
    ((CdRingRec *) pCd)->f18 = (u16)((((CdRingRec *) pCd)->f8 + 0x7FF) >> 11);
    ((CdRingRec *) pCd)->f28 = ((CdRingRec *) pCd)->f14;
    ((CdRingRec *) pCd)->fC = ((CdRingRec *) pCd)->f8;

    cdFlushCommandQueue();
    cdIntToPos(((CdRingRec *) pCd)->f28, (s32)D_800D52BC);
    cdSetReadyCallback(&cdRingReadyCallback);

    do { ret = CdIssueCommand(9, 0, 0, -1); } while (ret == 0);
    do { ret = CdIssueCommand(0xE, (s32)(cdPollToggle + 1), 0, -1); } while (ret == 0);
    do { ret = CdIssueCommand(0x15, (s32)D_800D52BC, 0, -1); } while (ret == 0);

    cdSetSyncCallback(&cdRingSyncCallback);

    do { ret = CdIssueCommand(6, (s32)D_800D52BC, 0, -1); } while (ret == 0);

    while (1) {
        ret = cdSync();

        if (ret == 1) {
            if ((cdStatus() & 0x20) == 0) {
                ((CdRingRec *) pCd)->f0 = 6;
            } else if (((CdRingRec *) pCd)->fC == 0 && ((CdRingRec *) pCd)->f18 == 0) {
                if (M2C_FIELD(D_800D52D7, u8 *, 0) == M2C_FIELD(D_800D52D7, u8 *, -1) || M2C_FIELD(D_800D52D7, u8 *, -0x1D) == 1) {
                    ((CdRingRec *) pCd)->f0 = 0;
                } else {
                    ((CdRingRec *) pCd)->f0 = 4;
                }
                ((CdRingRec *) pCd)->f35 = 0;
                do { ret = CdIssueCommand(9, 0, 0, -1); } while (ret == 0);
            }
        } else {
            gCdReadTimeoutCnt++;
            if (gCdReadTimeoutCnt > 600) {
                D_8009A3C8 = 0;
                ((CdRingRec *) pCd)->f0 = 6;
            }
        }

        if (waitMode != 0) {
            taskSleep(1);
        } else {
            vblankTimer(0);
        }

        if (((CdRingRec *) pCd)->f0 > 1) {
            goto retry;
        }

        if (((CdRingRec *) pCd)->f0 == 0) {
            return M2C_FIELD(pCd, u32 *, 0x10);
        }
    }
}
