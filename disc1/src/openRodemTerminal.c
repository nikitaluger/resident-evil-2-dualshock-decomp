typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

void func_8003A8CC(void *, void *);
M2C_UNK TaskSleep(M2C_UNK);
s32 rodemWindowAnimate(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK clearRodemConsole();
M2C_UNK flushRodemText(M2C_UNK);
M2C_UNK stageSoundEffect(M2C_UNK, M2C_UNK);
extern M2C_UNK D_800A2708;
extern u8 gNextCutNo[];
extern s8 gRodemWindowClosing;
extern s8 gMainVloop;
extern s8 D_800DFC1B;
extern void *gRodemWorkBuf;

/**
 * Opens the Rodem text terminal: clears the console, expands the terminal layout table into the work
 * buffer, initialises the window state and records the previous terminal mode. When `animate` is set
 * it also plays the opening sound and animates the window open, flushing text each frame until the
 * animation finishes.
 */
void openRodemTerminal(s32 mode, s32 animate) {
    M2C_UNK *tableEntry;
    s32 workOfs;
    u32 i;
    void *workBuf;

    workBuf = gRodemWorkBuf;
    gMainVloop = 0;
    clearRodemConsole();
    i = 0;
    tableEntry = &D_800A2708;
    workOfs = 0x300;
    do {
        func_8003A8CC(workBuf + workOfs, tableEntry);
        tableEntry += 4;
        i += 1;
        workOfs += 0x10;
    } while (i < 0x16CU);
    M2C_FIELD(workBuf, s8 *, 0x2DA) = 0x40;
    M2C_FIELD(workBuf, s8 *, 3) = 0;
    M2C_FIELD(workBuf, s8 *, 2) = 0;
    M2C_FIELD(workBuf, s8 *, 0x2D5) = 0;
    M2C_FIELD(workBuf, s8 *, 0x2D8) = 0;
    M2C_FIELD(workBuf, s8 *, 0x2DB) = 4;
    M2C_FIELD(workBuf, s8 *, 0x2DC) = 0;
    M2C_FIELD(workBuf, u8 *, 0x2DD) = (u8) gNextCutNo[0];
    gNextCutNo[0] = mode;
    D_800DFC1B = 1;
    TaskSleep(1);
    if (animate != 0) {
        stageSoundEffect(0x02060000, 0);
        gRodemWindowClosing = 0;
loop_4:
        if (rodemWindowAnimate(0xC, 0xA, 0xFC, 0x8B) != 0) {
            flushRodemText(0x16C);
            TaskSleep(1);
            goto loop_4;
        }
    }
}
