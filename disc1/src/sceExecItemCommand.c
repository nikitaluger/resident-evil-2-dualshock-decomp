/* identical to func_80058638 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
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

s32 findItemSlotById();
s32 removeInventoryItem();
extern char Inventory[];
extern char gItemWork[];
extern char gItemSlotSize[];

/**
 * Executes a 3-byte item command from an SCE task: looks up the inventory slot for the item id,
 * subtracts the requested quantity, and clears the slot's id, count and size once the count reaches
 * zero before removing it. Advances the task data pointer by 3 and returns 1.
 */
s32 sceExecItemCommand(void *arg0) {
    s32 slotOfs;
    s32 slot;
    s8 count;
    void *pCmd;

    pCmd = M2C_FIELD(arg0, s32 **, 0x1C);
    M2C_FIELD(arg0, s32 **, 0x1C) = (void *) (pCmd + 3);
    slot = findItemSlotById(M2C_FIELD(pCmd, u8 *, 1));
    slotOfs = slot * 4;
    if (slot >= 0) {
        count = *(gItemWork + slotOfs) - M2C_FIELD(pCmd, u8 *, 2);
        *(gItemWork + slotOfs) = count;
        if (!(count & 0xFF)) {
            *(Inventory + slotOfs) = 0;
            *(gItemWork + slotOfs) = 0;
            *(gItemSlotSize + slotOfs) = 0;
        }
        removeInventoryItem(slotOfs);
    }
    return 1;
}
