/* identical to func_8008AB2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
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

void cdEnableSystem(void); /* matched callee */
M2C_UNK cdDisableSystem();                            /* extern */
M2C_UNK dsRestoreEventHook(M2C_UNK *, s32);              /* extern */
extern M2C_UNK gDsQueue;
extern s32 gDsQueueHead;
extern s32 gDsQueueCurrentSlot;
extern s32 gDsQueueCount;

/**
 * Reset the CD command queue: clear all 8 gDsQueue entries and the head/current/count indices, sync
 * any pending CD command, then re-enable the CD system.
 */
void dsCQInit(void) {
    M2C_UNK *pEntry;
    s32 i;
    s32 n;
    void *pByte;

    cdDisableSystem();
    i = 0;
    pEntry = &gDsQueue;
    gDsQueueCount = 0;
    gDsQueueCurrentSlot = 0;
    gDsQueueHead = 0;
    do {
        n = 3;
        pByte = (s8 *) pEntry + 3;
        M2C_FIELD(pEntry, s32 *, 0) = 0;
        M2C_FIELD(pEntry, s8 *, 4) = 0;
loop_2:
        M2C_FIELD(pByte, s8 *, 5) = 0;
        n -= 1;
        pByte -= 1;
        if (n >= 0) {
            goto loop_2;
        }
        M2C_FIELD(pEntry, s32 *, 0xC) = 0;
        M2C_FIELD(pEntry, s32 *, 0x10) = 0;
        M2C_FIELD(pEntry, s32 *, 0x14) = 0;
        i += 1;
        pEntry += 6;
    } while (i < 8);
    dsRestoreEventHook(pEntry, i);
    cdEnableSystem();
}
