typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct S190_Top {
    u8 pad[0x24];
    s32 f24;
} S190_Top;
s32 RotMatrix();
s32 CompM();
s32 vsyncService();
void jointsTrans(void *arg0, void *arg1, u8 *arg2);
s32 sortAidaJointParts();
void copyAidaMirrorParts(void *arg0);
s32 checkMirrorCutPlane(s32 arg0, u8 arg1, void *arg2);
extern char gAidaJhHead01[];
extern char gAidaJhHead12[];
extern char gAidaJhHead15[];
extern char gAidaJhHead09[];
extern char gAidaJhHead0C[];
extern S190_Top *gCurrentRoom;
extern u8 gMirrorFlag;
extern s32 gGameStatusFlags;
extern s16 gCutNo;
extern Blk32 GsWSMATRIX;
extern Blk32 gMirrorWsMatrix;

/**
 * Builds Ada's skeleton matrices, transforms the five joint heads, sorts the resulting primitives, and
 * redraws through the mirror when the active room cut requires it.
 */
void calcAidaJointMatrices(void *arg0) {
    Blk32 savedWsMatrix;
    s8 *limbMatrix;
    s8 *jointMatrix;
    s8 *parts;

    parts = *(s8 **)((s8 *)arg0 + 0x198);
    RotMatrix((u8 *)arg0 + 0x74, (u8 *)arg0 + 0x24);
    jointMatrix = parts + 0x48;
    CompM((u8 *)arg0 + 0x24, parts + 0x18, jointMatrix);
    limbMatrix = parts + 0xAC + 0x48;
    CompM(jointMatrix, parts + 0xAC + 0x18, limbMatrix);
    CompM(limbMatrix, parts + 0x158 + 0x18, parts + 0x158 + 0x48);
    CompM(limbMatrix, parts + 0x374, parts + 0x3A4);
    CompM(jointMatrix, parts + 0x624, parts + 0x654);
    CompM(jointMatrix, parts + 0x828, parts + 0x858);
    vsyncService(1);
    jointsTrans(arg0, parts, (u8 *)gAidaJhHead01);
    jointsTrans(arg0, parts, (u8 *)gAidaJhHead12);
    jointsTrans(arg0, parts, (u8 *)gAidaJhHead15);
    jointsTrans(arg0, parts, (u8 *)gAidaJhHead09);
    jointsTrans(arg0, parts, (u8 *)gAidaJhHead0C);
    vsyncService(1);
    sortAidaJointParts(arg0);
    if ((gGameStatusFlags & 0x10000) && (gMirrorFlag == 2 || checkMirrorCutPlane(gCurrentRoom->f24 + (gCutNo << 5), gMirrorFlag, (u8 *)arg0 + 0x38) != 0)) {
        s8 *savedParts;
        copyAidaMirrorParts(arg0);
        savedParts = *(s8 **)((s8 *)arg0 + 0x198);
        *(s8 **)((s8 *)arg0 + 0x198) = *(s8 **)((s8 *)arg0 + 0x1A4);
        jointsTrans(arg0, parts, (u8 *)gAidaJhHead01);
        jointsTrans(arg0, parts, (u8 *)gAidaJhHead12);
        jointsTrans(arg0, parts, (u8 *)gAidaJhHead15);
        jointsTrans(arg0, parts, (u8 *)gAidaJhHead09);
        jointsTrans(arg0, parts, (u8 *)gAidaJhHead0C);
        savedWsMatrix = GsWSMATRIX;
        GsWSMATRIX = gMirrorWsMatrix;
        sortAidaJointParts(arg0);
        GsWSMATRIX = savedWsMatrix;
        *(s8 **)((s8 *)arg0 + 0x198) = savedParts;
    }
}
