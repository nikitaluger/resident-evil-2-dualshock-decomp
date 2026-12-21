typedef struct Actor {
    u8 pad0[0x198];
    u8 *parts;          /* 0x198: character part work array */
} Actor;

typedef struct {
    s32 w[8];
} Matrix32;

extern Actor *gMotionWork;
extern Matrix32 gCameraMatrix;
extern DoorWork g_doorWork;
extern s32 gDoorOrbitDist;
extern s16 gDoorViewAngle;
extern u16 gDoorViewAngleAdd;
extern s32 gDoorOrbitDistStep;
extern u8 gDoorTransitionCnt;
extern u8 gDoorTransitionLen;
extern u8 gDoorFlags;

s32 sinQ12(s32 angle);
s32 cosQ12(s32 angle);
void buildLookAtMatrix(void *eye, void *target);
void setGeomScreen(s32 h);

/**
 * Updates the camera used while walking through a door.  As the transition
 * counts down it sweeps an angle, orbits the view around the door, eases the
 * view position and target toward the character, and finally loads the
 * look-at matrix and projection distance into the GTE.
 */
void updateCameraOrbitView(void) {
    s32 phaseAngle;
    s32 orbitAngle;
    DoorWork *pDoor;
    DoorWork *pView;
    s32 *pPart;
    s32 phaseScale;

    {
        u8 cntMax;
        u8 cnt;
        cntMax = gDoorTransitionLen;
        cnt = gDoorTransitionCnt;
        phaseAngle = (((cntMax - cnt) << 11) / cntMax) - 0x400;
    }

    pPart = (s32 *)(gMotionWork->parts + 0x48);
    phaseScale = sinQ12(phaseAngle) + 0x1000;

    pView = &g_doorWork;
    pDoor = pView;
    orbitAngle = gDoorViewAngle - ((gDoorViewAngleAdd * phaseScale) >> 13);

    orbitAngle &= 0xFFF;
    if (gDoorFlags & 0x40) {
        if (gDoorTransitionCnt == 0x50) {
            gDoorOrbitDistStep = gDoorOrbitDistStep / 2;
        }
        gDoorOrbitDist = ((gDoorOrbitDistStep * (cosQ12(phaseAngle * 3 + 0xC00) + 0x1000)) >> 12) + 0x9C4;
    } else {
        gDoorOrbitDist = gDoorOrbitDist - gDoorOrbitDistStep;
    }

    pView->rcut.View_p[0] = pDoor->cx + ((pDoor->dist * cosQ12(orbitAngle)) >> 12);

    pView->rcut.View_p[2] = pDoor->cz + ((pDoor->dist * sinQ12(orbitAngle)) >> 12);
    pView->rcut.View_p[1] = pDoor->py + ((pDoor->py_add * phaseScale) >> 13);

    pDoor->cx += (pPart[5] - pDoor->cx) / 30;
    pDoor->cz += (pPart[7] - pDoor->cz) / 30;
    pView->rcut.View_r[0] += (pPart[5] - pView->rcut.View_r[0]) / 30;

    {
        s32 targetZ;

        targetZ = pPart[7];

        pView->rcut.View_r[1] = pDoor->ry + (((s32)(pDoor->ry_add * phaseScale)) >> 13);
        (pView->rcut.View_r[2]) += (targetZ - (pView->rcut.View_r[2])) / 30;
        pView->rcut.View_r[2] = (pView->rcut.View_r[2]);
    }

    buildLookAtMatrix(&pView->rcut.View_p[0], &pView->rcut.View_r[0]);

    if ((u16)(pView->rcut.ViewR >> 7) >= 0xD1) {
        pView->rcut.ViewR = pView->rcut.ViewR - 0x80;
    }

    setGeomScreen((u16)pView->rcut.ViewR >> 7);

    gte_SetRotMatrix(gCameraMatrix.w);
    gte_SetTransMatrix(gCameraMatrix.w);
}
