/* identical to initBattleModeDoorData in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void setBitFlag(s32, u32); /* matched callee */
s32 checkBitFlag(s32, u32); /* matched callee */
M2C_UNK setSoundTableEntry(s32);                         /* extern */
extern M2C_UNK gCommonFlags;
extern M2C_UNK D_800D4874;

/**
 * Battle-mode door-transition hook. When at least seven of the eight highest item flags are set, it
 * latches the shared flag at bit 0xFC and programs banks 1-3 of the sound-control table with 0xFF34,
 * skipping the reserved slots.
 */
void initBattleModeDoorData(void) {
    u32 itemBit;
    u32 bank1Slot;
    u32 bank2Slot;
    u32 bank3Slot;
    u32 itemFlagCount;

    itemFlagCount = 0;
    if (checkBitFlag((s32) &gCommonFlags, 0xFCU) == 0) {
        itemBit = 0xF8;
        do {
            if (checkBitFlag((s32) &D_800D4874, itemBit) != 0) {
                itemFlagCount += 1;
            }
            itemBit += 1;
        } while (itemBit < 0x100U);
        if (itemFlagCount >= 7U) {
            setBitFlag((s32) &gCommonFlags, 0xFCU);
            setSoundTableEntry(0x0105FF34);
            bank1Slot = 7;
            do {
                if (bank1Slot == 0xF) {
                    bank1Slot = 0x10;
                }
                setSoundTableEntry((bank1Slot << 0x10) | 0x0100FF34);
                bank1Slot += 1;
            } while (bank1Slot < 0x18U);
            bank2Slot = 0;
            do {
                if (bank2Slot == 8) {
                    bank2Slot = 9;
                }
                if (bank2Slot == 0x17) {
                    bank2Slot = 0x19;
                }
                setSoundTableEntry((bank2Slot << 0x10) | 0x0200FF34);
                bank2Slot += 1;
            } while (bank2Slot < 0x1CU);
            bank3Slot = 0;
            do {
                if (bank3Slot == 5) {
                    bank3Slot = 7;
                }
                setSoundTableEntry((bank3Slot << 0x10) | 0x0300FF34);
                bank3Slot += 1;
            } while (bank3Slot < 0xCU);
        }
    }
}


