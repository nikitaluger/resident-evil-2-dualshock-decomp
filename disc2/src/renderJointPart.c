typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct RoomWork {
    u8 pad[0x24];
    s32 viewCut;   /* 0x24: base of the current view-cut data */
} RoomWork;
typedef struct JointWork {
    u8 pad0[0x198];
    void *parts;       /* 0x198: current joint-part records */
    u8 pad19C[0x1A4 - 0x19C];
    void *partsCopy;   /* 0x1A4: shadow copy used by the mirror pass */
} JointWork;
extern RoomWork *gRoomWork;
extern s32 gGameStatusFlag;
extern u8 gMirrorMode;
extern s16 gViewIndex;
extern u8 g_jointHead[];
extern Blk32 gCameraMatrix;
extern Blk32 gMirrorCameraMatrix;

void blendJointVertexNormals(JointWork *arg0, void *arg1, u8 *arg2);
void sortJointPart(JointWork *arg0, void *arg1);
void copyJointParts(JointWork *arg0);
s32 CheckMirrorVisible(s32 arg0, u8 arg1, void *arg2);

/** Renders one joint part and, if the part shows up in a mirror, renders the
 *  mirrored copy too.  It blends the part's vertex normals and sorts/draws it,
 *  then swaps in the shadow part buffer and the mirror camera matrix for a
 *  second pass before restoring both. */
void renderJointPart(JointWork *pWork) {
    Blk32 savedCamera;
    void *parts;
    void *savedParts;

    parts = pWork->parts;
    blendJointVertexNormals(pWork, parts, g_jointHead);
    sortJointPart(pWork, parts);
    if ((gGameStatusFlag & 0x10000) && ((gMirrorMode == 2) || (CheckMirrorVisible(gRoomWork->viewCut + (gViewIndex << 5), gMirrorMode, (u8 *)pWork + 0x38) != 0))) {
        copyJointParts(pWork);
        savedParts = pWork->parts;
        pWork->parts = pWork->partsCopy;
        blendJointVertexNormals(pWork, parts, g_jointHead);
        savedCamera = gCameraMatrix;
        gCameraMatrix = gMirrorCameraMatrix;
        sortJointPart(pWork, pWork->parts);
        gCameraMatrix = savedCamera;
        pWork->parts = savedParts;
    }
}
