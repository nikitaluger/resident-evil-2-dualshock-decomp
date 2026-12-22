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

void setFlagBit(s32, u32); /* matched callee */
s32 isEventFlagSet(s32, u32); /* matched callee */
M2C_UNK setSpecialItemCodeEntry(s32);                         /* extern */
extern M2C_UNK Common_flg;
extern M2C_UNK gExBattleItemFlags;

/**
 * Counts the special-item flags (Item_flg bits 0xF8-0xFF). When at least seven are set and common flag
 * 0xFC is clear, it raises that common flag and programs the indexed table entries for groups 1-3
 * (group and index packed in the high three bytes, 0xFF34 as the value), skipping the listed indices.
 * Called from changeRoomByDoor in the EX Battle branch.
 */
void checkSpecialItemFlags(void) {
    u32 flagBit;
    u32 group1Index;
    u32 group2Index;
    u32 group3Index;
    u32 setCount;

    setCount = 0;
    if (isEventFlagSet((s32) &Common_flg, 0xFCU) == 0) {
        flagBit = 0xF8;
        do {
            if (isEventFlagSet((s32) &gExBattleItemFlags, flagBit) != 0) {
                setCount += 1;
            }
            flagBit += 1;
        } while (flagBit < 0x100U);
        if (setCount >= 7U) {
            setFlagBit((s32) &Common_flg, 0xFCU);
            setSpecialItemCodeEntry(0x0105FF34);
            group1Index = 7;
            do {
                if (group1Index == 0xF) {
                    group1Index = 0x10;
                }
                setSpecialItemCodeEntry((group1Index << 0x10) | 0x0100FF34);
                group1Index += 1;
            } while (group1Index < 0x18U);
            group2Index = 0;
            do {
                if (group2Index == 8) {
                    group2Index = 9;
                }
                if (group2Index == 0x17) {
                    group2Index = 0x19;
                }
                setSpecialItemCodeEntry((group2Index << 0x10) | 0x0200FF34);
                group2Index += 1;
            } while (group2Index < 0x1CU);
            group3Index = 0;
            do {
                if (group3Index == 5) {
                    group3Index = 7;
                }
                setSpecialItemCodeEntry((group3Index << 0x10) | 0x0300FF34);
                group3Index += 1;
            } while (group3Index < 0xCU);
        }
    }
}


