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

extern Eye_8019162C initDieDemoScreen;
extern Global_8019162C dieDemo;
extern s32 GsWSMATRIX[];
extern s32 gSystemFlg;

void setLookAtViewMatrix(Vec3_8019162C *arg0, Vec3_8019162C *arg1);
void setGeomScreen(s32 arg0);
void renderDieDemoBloodEffect(void);

/**
 * Sets up the death-demo camera matrices for the current frame, dispatches the active death-demo state
 * handler by index, and draws the overlay effect when the system flag enables it.
 */
void renderDieDemoFrame(void) {
    setLookAtViewMatrix(&initDieDemoScreen.eye, &initDieDemoScreen.tgt);
    setGeomScreen(0xD0);
    gte_SetRotMatrix(GsWSMATRIX);
    gte_SetTransMatrix(GsWSMATRIX);
    dieDemo.table[*(u16 *)dieDemo.p208]();
    if (gSystemFlg & 0x100) {
        renderDieDemoBloodEffect();
    }
}
