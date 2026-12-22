/* identical to func_801C143C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void clearWordBuffer(s32 *, s32); /* matched callee */
M2C_UNK cdReadSectors(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK bgSetMode(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK fadeSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fadeAdjust(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 fadeGetStatus(M2C_UNK);                         /* extern */
M2C_UNK taskSleep(M2C_UNK);                     /* extern */
M2C_UNK buildDrMovePrim(s32 *, s16 *, s16, M2C_UNK);  /* extern */
s32 getMessageCenterX(M2C_UNK, M2C_UNK);                /* extern */
s16 getMessageWidth(M2C_UNK);                         /* extern */
extern s32 gSysFlag;
extern s8 gStatusScreenBgFlag;
extern s32 *gSaveScreenWork;

/**
 * Initializes the memory card screen by fading out, loading the memory card background, building UI
 * layout rectangles, and setting up the screen work state before entering the menu loop.
 */
void initMemoryCardScreen(s32 cardFlag) {
    s16 sp10[4];
    s16 textX;
    s32 *work;

    work = gSaveScreenWork;
    fadeSet(0x101, 0, 7, 3);
    fadeAdjust(1, 0, 0, 0);
    fadeSet(0x102, 0, 7, 3);
    fadeAdjust(2, 0, 0, 0);
    fadeSet(0x103, 0, 7, 1);
    fadeAdjust(3, 0, 0, 0);
    clearWordBuffer(work, 0x47B);
    gStatusScreenBgFlag = 2;
    cdReadSectors(0xE8, 0x80198000, 0, "MEMORY CARD BG");
    bgSetMode(0, 0);
    fadeSet(0x200, -0x1800, 7, 1);
loop_1:
    if (fadeGetStatus(0) == 0) {
        taskSleep(1);
        goto loop_1;
    }
    sp10[0] = (s16) ((s32) (0x68 - getMessageWidth(0x22)) / 2);
    sp10[2] = 0x140 - (((s32) (0x68 - getMessageWidth(0x22)) / 2) * 2);
    sp10[1] = 0x114;
    sp10[3] = 0xE;
    buildDrMovePrim((s8 *) (s8 *) work + 0x9F4, sp10, sp10[0], 0x24);
    sp10[1] = 0x18C;
    sp10[3] = 0x14;
    buildDrMovePrim((s8 *) work + 0xA24, sp10, sp10[0], 0x9C);
    sp10[1] = 0x24;
    sp10[3] = 0xE;
    buildDrMovePrim((s8 *) work + 0xA0C, sp10, sp10[0], 0x114);
    sp10[1] = 0x9C;
    sp10[3] = 0x14;
    buildDrMovePrim((s8 *) work + 0xA3C, sp10, sp10[0], 0x18C);
    M2C_FIELD(work, s16 *, 0x18) = 0;
    M2C_FIELD(work, s16 *, 0x24) = (s16) (((s32) (0x68 - getMessageWidth(0x22)) / 2) - 4);
    M2C_FIELD(work, s16 *, 0x26) = 0x32;
    M2C_FIELD(work, s16 *, 0x28) = (s16) (getMessageWidth(0x22) + 0xE2);
    M2C_FIELD(work, s16 *, 0x2A) = 0x6A;
    M2C_FIELD(work, s16 *, 0x11DA) = 0;
    textX = getMessageCenterX(0x46, 1) - 0xB;
    M2C_FIELD(work, s16 *, 0x11E4) = textX;
    M2C_FIELD(work, s16 *, 0x11DC) = textX;
    M2C_FIELD(work, s16 *, 0x11DE) = 0x3C;
    M2C_FIELD(work, s16 *, 0x11E6) = 0x88;
    M2C_FIELD(work, s16 *, 0x11E8) = 0xE6;
    M2C_FIELD(work, s16 *, 0x11E0) = 0xE6;
    M2C_FIELD(work, s16 *, 0x11EA) = 0x2A;
    M2C_FIELD(work, s16 *, 0x11E2) = 0x2A;
    M2C_FIELD(work, s8 *, 0x11D7) = 1;
    M2C_FIELD(work, s8 *, 0x11D8) = 1;
    M2C_FIELD(work, s8 *, 0x15) = 0;
    M2C_FIELD(work, s16 *, 0x1A) = 0;
    M2C_FIELD(work, s8 *, 0x16) = 0;
    M2C_FIELD(work, s8 *, 0x17) = 0;
    M2C_FIELD(work, s8 *, 0x11D5) = 0;
    M2C_FIELD(work, s8 *, 0x11D6) = 0;
    if (!(cardFlag & 0xFF) || (gSysFlag & 0x01000000)) {
        M2C_FIELD(work, s8 *, 0x11D8) = 0;
    }
    M2C_FIELD(work, s8 *, 0x11D4) = 0;
    if (gSysFlag & 0x01080000) {
        M2C_FIELD(work, s8 *, 0x11D4) = 1;
    }
    taskSleep(2);
}
