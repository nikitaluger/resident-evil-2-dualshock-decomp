s32 closeThread();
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

s32 closeThread(s32);              /* extern */
s32 EnterCriticalSection();         /* extern */
s32 ExitCriticalSection();          /* extern */
extern char gCdAsyncSlots[];

/* One CD asynchronous request slot; gCdAsyncSlots holds them 0x80 bytes apart. */
typedef struct {
    u16 activeFlag;  /* 0x00: non-zero while the slot is busy */
    s16 pad02;
    s32 unk04;
    s32 handle;      /* 0x08: passed to the CD helper on release */
    s8 pad0C[0x74];
} CdAsyncSlot;

/**
 * Releases CD async slot `index`: if the slot is busy, clears its busy flag and,
 * with interrupts disabled, hands the slot's handle to the CD helper.
 */
void releaseCdAsyncSlotAt(s32 index) {
    CdAsyncSlot *slot;

    slot = (CdAsyncSlot *)(gCdAsyncSlots + (index << 7));
    if (slot->activeFlag != 0) {
        slot->activeFlag = 0;
        EnterCriticalSection();
        closeThread(slot->handle);
        ExitCriticalSection();
    }
}
