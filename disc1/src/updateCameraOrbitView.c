typedef struct S39_Obj {
    s32 m0;
    u8 pad4[0x14C - 4];
    s32 m14C;
    u8 pad150[0x180 - 0x150];
    s32 m180;
    s32 m184;
    u8 pad188[0x198 - 0x188];
    s32 m198;
    u8 pad19C[0x204 - 0x19C];
    void (*fp204)(void *);
    void (*fp208)(void *);
} S39_Obj;

typedef struct S39_G2 {
    u8 pad0[0x2];
    u16 f02;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
    s32 f40;
    s32 f44;
} S39_G2;

typedef struct Blk32_t {
    s32 w[8];
} Blk32_t;

extern S39_Obj *pEnemy;
extern Blk32_t GsWSMATRIX;
extern S39_G2 Dworkext;
extern s32 gDoorTransitionDist;
extern s16 D_800DCC04;
extern u16 D_800DCC06;
extern s32 D_800DCC08;
extern u8 gDoorTransitionCur;
extern u8 gDoorTransitionMax;
extern u8 gDoorTransitionFlg;

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void setLookAtViewMatrix(void *arg0, void *arg1);
void setGeomScreen(s32 arg0);

/**
 * Updates the orbit camera view: computes eye/target positions from Dworkext parameters and the
 * current target object, lerps the view toward the target, builds the look-at matrix, and applies
 * the projection screen distance to the GTE.
 */
void updateCameraOrbitView(void) {
    s32 angle;
    s32 yaw;
    S39_G2 *work;
    S39_G2 *cam;
    s32 *targetPos;
    s32 sinVal;

    {
        u8 max;
        u8 cur;
        max = gDoorTransitionMax;
        cur = gDoorTransitionCur;
        angle = (((max - cur) << 11) / max) - 0x400;
    }

    targetPos = (s32 *)(pEnemy->m198 + 0x48);
    sinVal = rsin(angle) + 0x1000;

    cam = &Dworkext;
    work = cam;
    yaw = D_800DCC04 - ((D_800DCC06 * sinVal) >> 13);

    yaw &= 0xFFF;
    if (gDoorTransitionFlg & 0x40) {
        if (gDoorTransitionCur == 0x50) {
            D_800DCC08 = D_800DCC08 / 2;
        }
        gDoorTransitionDist = ((D_800DCC08 * (rcos(angle * 3 + 0xC00) + 0x1000)) >> 12) + 0x9C4;
    } else {
        gDoorTransitionDist = gDoorTransitionDist - D_800DCC08;
    }

    cam->f04 = work->f40 + ((work->f20 * rcos(yaw)) >> 12);

    cam->f0C = work->f44 + ((work->f20 * rsin(yaw)) >> 12);
    cam->f08 = work->f34 + ((work->f2C * sinVal) >> 13);

    work->f40 += (targetPos[5] - work->f40) / 30;
    work->f44 += (targetPos[7] - work->f44) / 30;
    cam->f10 += (targetPos[5] - cam->f10) / 30;

    {
        s32 v;
        
        v = targetPos[7];
        
        cam->f14 = work->f38 + (((s32)(work->f30 * sinVal)) >> 13);
        (cam->f18) += (v - (cam->f18)) / 30;
        cam->f18 = (cam->f18);
    }

    setLookAtViewMatrix(&cam->f04, &cam->f10);

    if ((u16)(cam->f02 >> 7) >= 0xD1) {
        cam->f02 = cam->f02 - 0x80;
    }

    setGeomScreen((u16)cam->f02 >> 7);

    gte_SetRotMatrix(GsWSMATRIX.w);
    gte_SetTransMatrix(GsWSMATRIX.w);
}
