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

s32 cdSync(void); /* matched callee */
s32 CdIssueCommand(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern CdWork gCd;
extern u8 cdPollToggle;

/**
 * Ready-poll handler for a CD read or XA stream in progress.  Every other ready
 * poll it re-issues a GetlocL request, and it stops the transfer
 * (Xa_rtn_no = 3) when the drive reports no status, the current sector falls
 * behind the range start, or 61 polls pass without progress.
 */
void updateCdReadStatus(void) {
    u8 pollToggle;
    u8 timeCtr;

    if (cdSync() == 1) {
        pollToggle = cdPollToggle ^ 1;
        cdPollToggle = pollToggle;
        if (pollToggle != 0) {
            do {

            } while (CdIssueCommand(DslGetlocL, 0, 0, -1) == 0);
        }
        if (gCd.Status == 0) {
            gCd.Xa_rtn_no = 3;
        }
    }
    if (gCd.Current_sector < gCd.Start_sector) {
        gCd.Xa_rtn_no = 3;
    }
    timeCtr = gCd.Time_ctr + 1;
    gCd.Time_ctr = timeCtr;
    if ((u32) timeCtr >= 0x3DU) {
        gCd.Xa_rtn_no = 3;
    }
}
