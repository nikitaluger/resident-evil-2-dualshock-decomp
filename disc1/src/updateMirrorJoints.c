typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct RoomData {
    u8 pad[0x24];
    s32 cutData;
} RoomData;
typedef struct JointWork {
    u8 pad0[0x198];
    void *joints;
    u8 pad19C[0x1A4 - 0x19C];
    void *mirrorJoints;
} JointWork;
extern RoomData *pRoom;
extern s32 gStatusFlags;
extern u8 gMirrorFlag;
extern s16 Cut_no;
extern u8 D_8009ADBC[];
extern Blk32 GsWSMATRIX;
extern Blk32 gMirrorWsMatrix;

void jointsTrans(JointWork *arg0, void *arg1, u8 *arg2);
void sortJointPart(JointWork *arg0, void *arg1);
void copyAidaMirrorParts(JointWork *arg0);
s32 checkMirrorCutPlane(s32 arg0, u8 arg1, void *arg2);

/**
 * Transforms and sorts a model's joint parts. When the mirror status flag is set and the mirror is
 * enabled for the current cut/room, it also copies the mirrored parts, re-runs the transform against
 * the mirrored joint array using the mirror world matrix, and restores the original state.
 */
void updateMirrorJoints(JointWork *arg0) {
    Blk32 saved;
    void *joints;
    void *savedJoints;

    joints = arg0->joints;
    jointsTrans(arg0, joints, D_8009ADBC);
    sortJointPart(arg0, joints);
    if ((gStatusFlags & 0x10000) && ((gMirrorFlag == 2) || (checkMirrorCutPlane(pRoom->cutData + (Cut_no << 5), gMirrorFlag, (u8 *)arg0 + 0x38) != 0))) {
        copyAidaMirrorParts(arg0);
        savedJoints = arg0->joints;
        arg0->joints = arg0->mirrorJoints;
        jointsTrans(arg0, joints, D_8009ADBC);
        saved = GsWSMATRIX;
        GsWSMATRIX = gMirrorWsMatrix;
        sortJointPart(arg0, arg0->joints);
        GsWSMATRIX = saved;
        arg0->joints = savedJoints;
    }
}
