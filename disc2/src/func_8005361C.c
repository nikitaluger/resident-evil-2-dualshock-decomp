/* identical to func_80053644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void func_80053448(void); /* matched callee */
M2C_UNK copyWords16(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_80052C78();                            /* extern */
M2C_UNK initSceneTask(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK runSceneTasks();                            /* extern */
extern M2C_UNK gSceneRoutineTable;
extern void *gRoomWork;
extern s32 gSystemFlags;
extern s32 gSceneCurrentTaskPtr;
extern s8 gSceneUpdateActive;

void func_8005361C(void) {
    func_80053448();
    if (!(gSystemFlags & 0x02000000)) {
        copyWords16(0x1F800000, &gSceneRoutineTable, 0x400);
        func_80052C78();
        gSceneUpdateActive = 0;
        gSceneCurrentTaskPtr = M2C_FIELD(gRoomWork, s32 *, 0x4C);
        initSceneTask(0, 1);
        runSceneTasks();
    }
}
