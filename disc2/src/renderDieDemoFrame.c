/* identical to renderDieDemoFrame in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_8019162C;

typedef struct {
    u8 pad0[0x228C];
    Vec3_8019162C eye;
    Vec3_8019162C tgt;
} Eye_8019162C;

typedef struct {
    u8 pad0[0x1A4];
    void (*table[4])(void);
    u8 pad1B4[0x208 - 0x1B4];
    void *p208;
} Global_8019162C;

extern Eye_8019162C initDieDemoDisplay;
extern Global_8019162C gDiedemoCamera;
extern s32 gCameraMatrix[];
extern s32 gSysFlag;

void buildLookAtMatrix(Vec3_8019162C *arg0, Vec3_8019162C *arg1);
void setGeomScreen(s32 arg0);
void renderDieDemoBloodEffect(void);

/* Renders one diedemo cutscene frame: builds the look-at matrix from the stored eye/target, sets the screen geometry, applies the camera matrix, runs the current camera-cut function, and optionally draws the transition overlay. */ void renderDieDemoFrame(void) {
    buildLookAtMatrix(&initDieDemoDisplay.eye, &initDieDemoDisplay.tgt);
    setGeomScreen(0xD0);
    gte_SetRotMatrix(gCameraMatrix);
    gte_SetTransMatrix(gCameraMatrix);
    gDiedemoCamera.table[*(u16 *)gDiedemoCamera.p208]();
    if (gSysFlag & 0x100) {
        renderDieDemoBloodEffect();
    }
}
