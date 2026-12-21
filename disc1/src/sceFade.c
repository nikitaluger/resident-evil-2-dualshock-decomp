typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short x;
    short y;
    short w;
    short h;
} RECT;

typedef struct {
    short Kido;
    unsigned char pad[0x4A];
} FADE;

extern FADE gFadeWork[];

void setFadeMode(int, short, unsigned char, int);
void setFadeEntry(unsigned char, int, int, RECT *);

/**
 * Script command handler that applies a screen fade: it configures the fade work entry selected by the
 * command bytes (draw mode, speed, color mask, priority 7), resets that entry's level and full-screen
 * 320x240 rectangle, sets the starting level from the sign of the speed, and advances the script data
 * pointer past the 6-byte command. Returns 1.
 */
int sceFade(SCE_TASK *pTask) {
    unsigned char *cmd;
    unsigned int fadeNo;
    short speed;
    unsigned short speedU;
    short *pLevel;
    RECT rect;

    cmd = pTask->Data;
    fadeNo = cmd[1];
    speed = *(short *) (cmd + 4);
    speedU = (unsigned short) speed;
    rect.w = 0x140;
    rect.x = 0;
    rect.y = 0;
    rect.h = 0xF0;
    setFadeMode((unsigned short) (fadeNo | (cmd[2] << 8)), speed, cmd[3], 7);
    setFadeEntry(cmd[1], 0, 0, &rect);
    pLevel = &gFadeWork[fadeNo].Kido;
    if (speed != 0) {
        if (speed < 1) {
            *pLevel = (short) (speedU - 0x8000);
        } else {
            *pLevel = 0;
        }
    }
    pTask->Data = cmd + 6;
    return 1;
}
