typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct S94_Top {
    u8 pad[0x24];
    s32 f24;
} S94_Top;
typedef struct S94_Arg {
    u8 pad0[0x198];
    void *f198;
    u8 pad19C[0x1A4 - 0x19C];
    void *f1A4;
} S94_Arg;
extern S94_Top *pRoom;
extern s32 gStatusFlags;
extern u8 gMirrorFlag;
extern s16 Cut_no;
extern u8 D_8009ADBC[];
extern Blk32 GsWSMATRIX;
extern Blk32 gMirrorWsMatrix;

void jointsTrans(S94_Arg *arg0, void *arg1, u8 *arg2);
void sortJointPart(S94_Arg *arg0, void *arg1);
void copyAidaMirrorParts(S94_Arg *arg0);
s32 checkMirrorCutPlane(s32 arg0, u8 arg1, void *arg2);

void func_80019470(S94_Arg *arg0) {
    Blk32 saved;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = arg0->f198;
    jointsTrans(arg0, temp_s0, D_8009ADBC);
    sortJointPart(arg0, temp_s0);
    if ((gStatusFlags & 0x10000) && ((gMirrorFlag == 2) || (checkMirrorCutPlane(pRoom->f24 + (Cut_no << 5), gMirrorFlag, (u8 *)arg0 + 0x38) != 0))) {
        copyAidaMirrorParts(arg0);
        temp_s1 = arg0->f198;
        arg0->f198 = arg0->f1A4;
        jointsTrans(arg0, temp_s0, D_8009ADBC);
        saved = GsWSMATRIX;
        GsWSMATRIX = gMirrorWsMatrix;
        sortJointPart(arg0, arg0->f198);
        GsWSMATRIX = saved;
        arg0->f198 = temp_s1;
    }
}
