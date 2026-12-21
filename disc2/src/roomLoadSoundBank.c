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

extern s8 gRoomSoundBank[];
extern void *gRoomWork;
extern s32 gRoomSoundId;
extern s32 gRoomSoundId2;
extern s32 gRoomSoundBankId;

s16 openSoundBank(s32, s16, s32);
s32 releaseVabSlot(s8);
s8 initSoundBank(s8);

/**
 * Closes the current room sound bank, loads the bank ID from room work,
 * and retries open/init until both succeed.
 */
void roomLoadSoundBank(void) {
    s32 roomSoundId;
    s8 bankResult;
    s8 initResult;

    if (gRoomSoundBank[0] != -1) {
        releaseVabSlot(gRoomSoundBank[0]);
        gRoomSoundBank[0] = -1;
    }
    /*__repair_chain_scope*/do { roomSoundId = ((s32 *)gRoomWork)[2];
    gRoomSoundId = roomSoundId; } while (0);
    /*__repair_chain_scope*/do { gRoomSoundId2 = roomSoundId; } while (0);
    gRoomSoundBankId = ((s32 *)gRoomWork)[3];
    do {
        bankResult = openSoundBank(gRoomSoundBankId, 2, 0x14440);
        gRoomSoundBank[0] = bankResult;
    } while (bankResult == -1);
    do {
        initResult = initSoundBank(gRoomSoundBank[0]);
        gRoomSoundBank[0] = initResult;
    } while (initResult == -1);
}
