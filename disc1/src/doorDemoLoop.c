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

void runSceneTasks(void);
void updateDoorModels(void);
void MessPrint(u32 x, u32 y, u8 *msg, u32 attr);
void TaskSleep(u32 frames);

extern u8 gDoorMsgText[];
extern u16 gDoorMsgOfs;
extern void *pDoor;
extern s32 gSystemFlg;
extern u8 D_800D86E9;
extern s8 gMainVloop;

/* One entry of the door work array; only the attribute word is needed here. */
typedef struct {
    u8 pad00[0x144];
    u16 Attribute2;
} DoorWork;

extern DoorWork *gDoorWork[];

/* Game status block; the fields used here sit far inside it. */
typedef struct {
    s32 flags;
    u8 pad04[0x4C2A];
    s16 m4C2E;
    u8 pad4C30[0x2];
    s16 m4C32;
} StatusFlags;

extern StatusFlags gGameStatusFlags;

/* The current door; 0x22E is its frame counter. */
typedef struct {
    u8 pad00[0x22E];
    u16 frameCount;
} Door;

/* Offsets of the two lines of the two-line door message. */
typedef struct {
    u16 upper;
    u16 lower;
} MsgOffsets;

extern MsgOffsets gDoorMsgOfs2;

/**
 * Frame loop of the door demo, run as a task. It first waits out a system fade-out, then, while
 * D_800D86E9 is set, runs the scene tasks and door models once per frame, prints the door message
 * selected by the status flags while the door frame counter is inside its display window, advances
 * that counter and sleeps one frame.
 */
void doorDemoLoop(void) {
    if (gSystemFlg & 0x10000) {
        do {
            TaskSleep(1);
        } while (gSystemFlg & 0x10000);
    }
    if (!(gDoorWork[0]->Attribute2 & 0x8000)) {
        gMainVloop = 0;
    }
    if (D_800D86E9 != 0) {
        do {
            if (!(gGameStatusFlags.flags & 0x20000)) {
                gGameStatusFlags.m4C2E = 0;
            }
            runSceneTasks();
            updateDoorModels();
            if ((u32) (((Door *) pDoor)->frameCount - 0x29) < 0xDBU) {
                if (gGameStatusFlags.m4C32 == 0x32) {
                    MessPrint(0x20, 0xC8, gDoorMsgOfs + gDoorMsgText, 0x4000);
                }
                if (gGameStatusFlags.m4C32 == 0x34) {
                    MessPrint(0x20, 0xB8, gDoorMsgOfs2.upper + gDoorMsgText, 0x4000);
                    MessPrint(0x20, 0xC8, gDoorMsgOfs2.lower + gDoorMsgText, 0x4000);
                }
            }
            ((Door *) pDoor)->frameCount = (u16) (((Door *) pDoor)->frameCount + 1);
            TaskSleep(1);
        } while (D_800D86E9 != 0);
    }
}
