typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad[0x24];
    s32 m24;
} Rec;

extern MATRIX GsWSMATRIX;
extern MATRIX GsIDMATRIX;
extern MATRIX gMirrorWsMatrix;
extern u8 *pRoom;
extern u8 gMirrorFlag;
extern s16 D_800CFB7E;
extern s16 Cut_no;

void func_8002E93C(void *arg0, void *arg1, s32 arg2, s16 arg3);
void setLookAtViewMatrix(void *arg0, void *arg1);
void CompM(void *arg0, void *arg1, void *arg2);

void func_8002ED30(void)
{
    MATRIX m;
    MATRIX save;
    MATRIX work;

    func_8002E93C((void *)(((Rec *)pRoom)->m24 + (Cut_no << 5)),
                  &work, gMirrorFlag, D_800CFB7E);
    save = GsWSMATRIX;
    setLookAtViewMatrix(&work.m[0][2], &work.m[2][2]);
    m = GsIDMATRIX;
    {
        s32 v;
        if (gMirrorFlag != 2) {
            v = m.m[0][0];
            m.m[0][0] = -v;
        } else {
            v = m.m[1][1];
            m.m[1][1] = -v;
        }
    }
    CompM(&m, &GsWSMATRIX, &gMirrorWsMatrix);
    GsWSMATRIX = save;
}
