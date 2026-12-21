/* identical to func_8002ED30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad[0x24];
    s32 m24;
} Rec;

extern MATRIX gCameraMatrix;
extern MATRIX gIdentityMatrix;
extern MATRIX gMirrorCameraMatrix;
extern u8 *gRoomWork;
extern u8 gMirrorMode;
extern s16 gMirrorAngle;
extern s16 gViewIndex;

void mirrorMatrix(void *arg0, void *arg1, s32 arg2, s16 arg3);
void buildLookAtMatrix(void *arg0, void *arg1);
void ComposeMatrix(void *arg0, void *arg1, void *arg2);

/* Builds the mirror/reflection camera matrix from room data: look-at + axis flip + matrix compose. */ void buildMirrorCameraMatrix(void)
{
    MATRIX m;
    MATRIX save;
    MATRIX work;

    mirrorMatrix((void *)(((Rec *)gRoomWork)->m24 + (gViewIndex << 5)),
                  &work, gMirrorMode, gMirrorAngle);
    save = gCameraMatrix;
    buildLookAtMatrix(&work.m[0][2], &work.m[2][2]);
    m = gIdentityMatrix;
    {
        s32 v;
        if (gMirrorMode != 2) {
            v = m.m[0][0];
            m.m[0][0] = -v;
        } else {
            v = m.m[1][1];
            m.m[1][1] = -v;
        }
    }
    ComposeMatrix(&m, &gCameraMatrix, &gMirrorCameraMatrix);
    gCameraMatrix = save;
}
