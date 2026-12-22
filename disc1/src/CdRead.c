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

s32 cdGetReadStatus();
s32 getCdDriveStatus();
s32 TaskSleep();
s32 vsyncService();
s32 dsCQEnqueue();
s32 dsCQInit();
s32 framesToTimecode();
s32 setDsCommandHook();
s32 setDsEventHook();
extern char gCdFileInfoTable[];
extern char gCdPosLo[];
extern char gCdFilePosHi[];
extern char gCdFileReadTable[];
extern s32 D_8009A40C;
extern s32 gCdReadStallCount;
extern char gCdReadToggle[];
extern char gCdWork[];
extern char gCdFpos[];
extern u8 D_800D531F[];
extern s32 CdSyncCallback;
extern s32 cdReadCallback;

typedef struct { u8 f0; u8 pad_1[0x2]; s8 f3; u8 pad_4[0x4]; u32 f8; u32 fC; u8 pad_10[0x4]; s32 f14; u16 f18; s16 f1A; s16 f1C; u8 f1E; s8 f1F; s32 f20; u8 pad_24[0x4]; s32 f28; u8 pad_2C[0x4]; u32 * f30; u8 pad_34[0x1]; s8 f35; s8 f36; } PtrRec_pCd;
/**
 * Reads a CD file by file ID into a buffer, issuing PSX CD-ROM commands and waiting for completion or
 * retrying on errors. Returns the number of bytes read.
 */
u32 CdRead(u32 fileId, u32 *dst, u32 mode, u8 *checksum) {
    s8 *cdWork = (s8 *)gCdWork;
    s32 status;
    u32 prevMode;

    prevMode = mode;

retry:
    mode = prevMode;

    if (mode < 2) {
        ((PtrRec_pCd *) cdWork)->f1E = (u8)*(gCdFileReadTable + (fileId << 3));
        ((PtrRec_pCd *) cdWork)->f8 = M2C_FIELD(gCdFileInfoTable + (fileId << 3), u32 *, 0);
        ((PtrRec_pCd *) cdWork)->f14 = (M2C_FIELD(gCdFilePosHi + (fileId << 3), u8 *, 0) << 16) + M2C_FIELD(gCdPosLo + (fileId << 3), u16 *, 0);
    } else {
        mode -= 2;
    }

    gCdReadStallCount = 0;

    ((PtrRec_pCd *) cdWork)->f0 = 1;
    ((PtrRec_pCd *) cdWork)->f3 = 1;
    ((PtrRec_pCd *) cdWork)->f1C = (s16)fileId;
    ((PtrRec_pCd *) cdWork)->f30 = dst;
    ((PtrRec_pCd *) cdWork)->f1A = 0;
    M2C_FIELD(cdWork, s32 *, 0x10) = 0;
    ((PtrRec_pCd *) cdWork)->f35 = 0;
    ((PtrRec_pCd *) cdWork)->f20 = 0;
    ((PtrRec_pCd *) cdWork)->f1F = 0;
    ((PtrRec_pCd *) cdWork)->f36 = 0;
    ((PtrRec_pCd *) cdWork)->f18 = (u16)((((PtrRec_pCd *) cdWork)->f8 + 0x7FF) >> 11);
    ((PtrRec_pCd *) cdWork)->f28 = ((PtrRec_pCd *) cdWork)->f14;
    ((PtrRec_pCd *) cdWork)->fC = ((PtrRec_pCd *) cdWork)->f8;

    dsCQInit();
    framesToTimecode(((PtrRec_pCd *) cdWork)->f28, (s32)gCdFpos);
    setDsCommandHook(&CdSyncCallback);

    do { status = dsCQEnqueue(9, 0, 0, -1); } while (status == 0);
    do { status = dsCQEnqueue(0xE, (s32)(gCdReadToggle + 1), 0, -1); } while (status == 0);
    do { status = dsCQEnqueue(0x15, (s32)gCdFpos, 0, -1); } while (status == 0);

    setDsEventHook(&cdReadCallback);

    do { status = dsCQEnqueue(6, (s32)gCdFpos, 0, -1); } while (status == 0);

    while (1) {
        status = cdGetReadStatus();

        if (status == 1) {
            if ((getCdDriveStatus() & 0x20) == 0) {
                ((PtrRec_pCd *) cdWork)->f0 = 6;
            } else if (((PtrRec_pCd *) cdWork)->fC == 0 && ((PtrRec_pCd *) cdWork)->f18 == 0) {
                if (M2C_FIELD(D_800D531F, u8 *, 0) == M2C_FIELD(D_800D531F, u8 *, -1) || M2C_FIELD(D_800D531F, u8 *, -0x1D) == 1) {
                    ((PtrRec_pCd *) cdWork)->f0 = 0;
                } else {
                    ((PtrRec_pCd *) cdWork)->f0 = 4;
                }
                ((PtrRec_pCd *) cdWork)->f35 = 0;
                do { status = dsCQEnqueue(9, 0, 0, -1); } while (status == 0);
            }
        } else {
            gCdReadStallCount++;
            if (gCdReadStallCount > 600) {
                D_8009A40C = 0;
                ((PtrRec_pCd *) cdWork)->f0 = 6;
            }
        }

        if (mode != 0) {
            TaskSleep(1);
        } else {
            vsyncService(0);
        }

        if (((PtrRec_pCd *) cdWork)->f0 > 1) {
            goto retry;
        }

        if (((PtrRec_pCd *) cdWork)->f0 == 0) {
            return M2C_FIELD(cdWork, u32 *, 0x10);
        }
    }
}
