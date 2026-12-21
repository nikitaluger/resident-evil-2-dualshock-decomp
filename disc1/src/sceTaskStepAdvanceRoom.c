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

extern void *gCurrentRoom;

/* SCE task step: advances the task's sub-task pointer, writes a combined room/task word into the room's task data, and advances the sub-task pointer by 4. */ s32 sceTaskStepAdvanceRoom(void *task) {
    void *roomData;
    void *subTask;

    subTask = M2C_FIELD(task, M2C_UNK **, 0x1C);
    roomData = M2C_FIELD(gCurrentRoom, s32 *, 0x20) + ((M2C_FIELD(subTask, u8 *, 1) + 1) * 0x10);
    M2C_FIELD(roomData, u16 *, 8) = (u16) ((M2C_FIELD(roomData, u16 *, 8) & 0x7F) | (M2C_FIELD(subTask, u16 *, 2) & 0xFF80));
    M2C_FIELD(task, M2C_UNK **, 0x1C) = (void *) (subTask + 4);
    return 1;
}
