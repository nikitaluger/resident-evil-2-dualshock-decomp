/* identical to func_80073AB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 computeClut(s32 arg0, s32 arg1);
void addPrimitive(s32 *arg0, s32 *arg1);
extern u8 gDrawBufferId[];
extern s32 gGameStatusFlag;
extern u8 gDoorDemoType;
extern s16 D_800D5BE4;
extern s16 D_800D5BE6;
extern s16 D_800D5BE8;
extern s16 D_800D5BEA;
typedef struct Prim { u8 pad0[8]; s16 x; s16 y; u8 pad12[2]; s16 f14; u8 pad16[24]; } Prim;
typedef struct XY { u16 x; u16 y; } XY;
extern XY g_statusCursorMainPos[];
extern XY gStatusSubCursorPos[];
extern char D_800D6A40[];
extern char D_800D6B48[];
/**
 * Draws the status screen selection cursor primitives at the current menu coordinates, including the
 * secondary cursor when applicable.
 */
void drawStatusSelectionCursor(void) {
    s32 subBaseX;
    s32 subBaseY;
    s32 *ot;
    Prim *primMain;
    Prim *primSub;
    s32 baseX;
    s32 baseY;
    u32 subIndex;
    u32 mainIndex;
    u32 subCount;
    primMain = (Prim *)0x80198700;
    primSub = (Prim *)0x80198A00;
    mainIndex = 0xD;
    subCount = 0xA;
    ot = (gDrawBufferId[0] << 5) + (&gDrawBufferId[0] - 0x23E0);
    baseX = D_800D5BE4 - 0x33;
    baseY = D_800D5BE6 - 0xD;
    subBaseX = D_800D5BE8 + baseX;
    subBaseY = D_800D5BEA + baseY + 6;
    if (gDrawBufferId[0] != 0) { primMain = (Prim *)0x80198714; }
    do {
        mainIndex -= 1;
        primMain->x = (s16)(g_statusCursorMainPos[mainIndex].x + baseX);
        primMain->y = (s16)(g_statusCursorMainPos[mainIndex].y + baseY);
        addPrimitive(ot, (s32 *)primMain);
        primMain++;
    } while (mainIndex >= 4);
    if (gDoorDemoType == 0) {
        if (gGameStatusFlag & 0x10000000) {
            subIndex = subCount;
            do {
                subIndex -= 1; subCount -= 1;
                primSub->x = (s16)(gStatusSubCursorPos[subIndex].x + subBaseX);
                primSub->y = (s16)(gStatusSubCursorPos[subIndex].y + subBaseY);
                addPrimitive(ot, (s32 *)primSub);
                primSub++;
            } while (subCount >= 3);
        }
    }
    addPrimitive(ot, (gDrawBufferId[0] * 0xC) + D_800D6A40);
    do {
        mainIndex -= 1;
        primMain->x = (s16)(g_statusCursorMainPos[mainIndex].x + baseX);
        primMain->y = (s16)(g_statusCursorMainPos[mainIndex].y + baseY);
        primMain->f14 = computeClut(0, 0x1E6);
        addPrimitive(ot, (s32 *)primMain);
        primMain++;
    } while (mainIndex != 0);
    if ((gDoorDemoType == 0) && (gGameStatusFlag & 0x10000000)) {
        subIndex = subCount;
        do {
            subIndex -= 1;
            primSub->x = (s16)(gStatusSubCursorPos[subIndex].x + subBaseX);
            primSub->y = (s16)(gStatusSubCursorPos[subIndex].y + subBaseY);
            primSub->f14 = computeClut(0, 0x1E6);
            addPrimitive(ot, (s32 *)primSub);
            primSub++;
        } while (subIndex != 0);
    }
    addPrimitive(ot, (gDrawBufferId[0] * 0xC) + D_800D6B48);
}
