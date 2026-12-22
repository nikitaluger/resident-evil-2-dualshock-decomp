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
extern M2C_UNK gSceneRoutineTable;
extern void *gRoomWork;
extern s32 gSysFlags;
extern s32 gSceneTaskCursor;
extern s8 gSceneUpdateActive;
/* Scene update dispatcher: applies fades, refreshes the routine table, seeds the task table and runs one frame of scene tasks when the update is idle. */
void sceneUpdateFrame(void) {
    fadeAdjust2();
    if (!(gSysFlags & 0x02000000)) {
        copyWords16(0x1F800000, &gSceneRoutineTable, 0x400);
        updateRandomByte();
        gSceneUpdateActive = 0;
        gSceneTaskCursor = M2C_FIELD(gRoomWork, s32 *, 0x4C);
        initSceneTask(0, 1);
        runSceneTasks();
    }
}
