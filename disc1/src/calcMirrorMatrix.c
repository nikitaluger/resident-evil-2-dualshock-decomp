typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

/* Partial ROOM_WORK view: pRcut is the camera-cut table at offset 0x24. */
typedef struct {
    u8 pad[0x24];
    s32 pRcut;
} RoomWorkView;

extern MATRIX GsWSMATRIX;
extern MATRIX gIdentityMatrix;
extern MATRIX gMirrorWsMatrix;
extern u8 *gCurrentRoom;
extern u8 gMirrorFlag;
extern s16 gMirrorPlanePos;
extern s16 gCutNo;

void reflectMatrixAxis(void *arg0, void *arg1, s32 arg2, s16 arg3);
void setLookAtViewMatrix(void *arg0, void *arg1);
void CompM(void *arg0, void *arg1, void *arg2);

/**
 * Builds the mirrored world-screen matrix for the current camera cut.
 * It interpolates the cut's view matrix toward the mirror plane, reflects the
 * identity matrix on the axis the mirror faces, multiplies the two into
 * gMirrorWsMatrix, and restores GsWSMATRIX.
 */
void calcMirrorMatrix(void)
{
    MATRIX reflect;
    MATRIX savedWsMatrix;
    MATRIX cutView;

    reflectMatrixAxis((void *)(((RoomWorkView *)gCurrentRoom)->pRcut + (gCutNo << 5)),
                  &cutView, gMirrorFlag, gMirrorPlanePos);
    savedWsMatrix = GsWSMATRIX;
    setLookAtViewMatrix(&cutView.m[0][2], &cutView.m[2][2]);
    reflect = gIdentityMatrix;
    {
        s32 elem;
        if (gMirrorFlag != 2) {
            elem = reflect.m[0][0];
            reflect.m[0][0] = -elem;
        } else {
            elem = reflect.m[1][1];
            reflect.m[1][1] = -elem;
        }
    }
    CompM(&reflect, &GsWSMATRIX, &gMirrorWsMatrix);
    GsWSMATRIX = savedWsMatrix;
}
