s32 vblankTimer(s32 arg0);
typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct S190_Top {
    u8 pad[0x24];
    s32 f24;
} S190_Top;
s32 RotMatrix();
s32 ComposeMatrix();
s32 vblankTimer();
void blendJointVertexNormals(void *arg0, void *arg1, u8 *arg2);
s32 sortAidaJointParts();
void copyJointParts(void *arg0);
s32 CheckMirrorVisible(s32 arg0, u8 arg1, void *arg2);
extern char gJointVertexTable0[];
extern char gJointVertexTable1[];
extern char gJointVertexTable2[];
extern char gJointVertexTable3[];
extern char gJointVertexTable4[];
extern S190_Top *gRoomWork;
extern u8 gMirrorMode;
extern s32 gGameStatusFlag;
extern s16 gViewIndex;
extern Blk32 gCameraMatrix;
extern Blk32 gMirrorCameraMatrix;

/**
 * Builds the matrices of a jointed model (root joint first, then the chained child
 * joints), blends the vertex normals of each mesh, and submits the parts for drawing.
 * When the mirror flag is set and the mirror camera sees the model, it draws a second,
 * mirrored copy with the mirror camera matrix and restores everything afterwards.
 */
void drawJointModel(void *pWork) {
    Blk32 savedCamera;
    s8 *pChildMat;
    s8 *pJointMat;
    s8 *pModel;

    pModel = *(s8 **)((s8 *)pWork + 0x198);
    RotMatrix((u8 *)pWork + 0x74, (u8 *)pWork + 0x24);
    pJointMat = pModel + 0x48;
    ComposeMatrix((u8 *)pWork + 0x24, pModel + 0x18, pJointMat);
    pChildMat = pModel + 0xAC + 0x48;
    ComposeMatrix(pJointMat, pModel + 0xAC + 0x18, pChildMat);
    ComposeMatrix(pChildMat, pModel + 0x158 + 0x18, pModel + 0x158 + 0x48);
    ComposeMatrix(pChildMat, pModel + 0x374, pModel + 0x3A4);
    ComposeMatrix(pJointMat, pModel + 0x624, pModel + 0x654);
    ComposeMatrix(pJointMat, pModel + 0x828, pModel + 0x858);
    vblankTimer(1);
    blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable0);
    blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable1);
    blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable2);
    blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable3);
    blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable4);
    vblankTimer(1);
    sortAidaJointParts(pWork);
    if ((gGameStatusFlag & 0x10000) && (gMirrorMode == 2 || CheckMirrorVisible(gRoomWork->f24 + (gViewIndex << 5), gMirrorMode, (u8 *)pWork + 0x38) != 0)) {
        s8 *pSavedModel;
        copyJointParts(pWork);
        pSavedModel = *(s8 **)((s8 *)pWork + 0x198);
        *(s8 **)((s8 *)pWork + 0x198) = *(s8 **)((s8 *)pWork + 0x1A4);
        blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable0);
        blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable1);
        blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable2);
        blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable3);
        blendJointVertexNormals(pWork, pModel, (u8 *)gJointVertexTable4);
        savedCamera = gCameraMatrix;
        gCameraMatrix = gMirrorCameraMatrix;
        sortAidaJointParts(pWork);
        gCameraMatrix = savedCamera;
        *(s8 **)((s8 *)pWork + 0x198) = pSavedModel;
    }
}
