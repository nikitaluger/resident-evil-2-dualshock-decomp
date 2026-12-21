typedef struct {
    u8 pad0[0x1B4];
    DiedemoCameraState state;
} DiedemoCameraGlobal;

typedef struct {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} ActorPos;

typedef struct {
    u8 pad0[0x198];
    s32 *base;
} ActorList;

extern DiedemoCameraGlobal gDiedemoCamera;
extern s32 *gPartsTable;
extern ActorList *gPlayerPtr;
extern ActorList *g_pEnemy;
extern s32 gCameraMatrix[];

s32 sinQ12(s32 arg0);
s32 cosQ12(s32 arg0);
void buildLookAtMatrix(DiedemoVec3 *arg0, DiedemoVec3 *arg1);
void setGeomScreen(s32 arg0);

/**
 * Updates the death-demo camera for one frame. The current cut selects the
 * target actor; the eye orbits that target while the orbit distance and angle
 * animate, the look-at point smoothly follows it, and the result is turned into
 * the GTE view matrix.
 */
void updateDiedemoCamera(void) {
    DiedemoCameraState *cam;
    DiedemoViewWork *view;
    ActorPos *target;

    cam = &gDiedemoCamera.state;
    view = &cam->work;
    cam->orbitDist -= cam->orbitDistStep;
    switch (cam->cut->mode) {
    case 0:
        if ((cam->targetList & 1) == 0) {
            target = (ActorPos *)((s8 *)gPartsTable + cam->cut->index * 172 + 0x48);
        } else {
            target = (ActorPos *)((s8 *)g_pEnemy->base + cam->cut->index * 172 + 0x48);
        }
        break;
    case 1:
        target = (ActorPos *)((s8 *)gPlayerPtr->base + cam->cut->index * 172 + 0x48);
        break;
    default:
        break;
    }
    view->eye.y -= cam->eyeYOfs;
    cam->eyeYOfs = cam->eyeYOfs + cam->eyeYOfsStep;
    view->eye.x = target->x + ((cam->orbitDist * cosQ12(cam->orbitAngle)) >> 12);
    view->eye.z = target->z - ((cam->orbitDist * sinQ12(cam->orbitAngle)) >> 12);
    cam->orbitAngle = (cam->orbitAngle - cam->orbitAngleStep) & 0xFFF;
    view->tgt.x += (target->x - view->tgt.x) / 30;
    view->tgt.z += (target->z - view->tgt.z) / 30;
    { s32 ty = view->tgt.y + 0x12C; view->tgt.y += (target->y - ty) / 5; }
    buildLookAtMatrix(&view->eye, &view->tgt);
    setGeomScreen(0xD0);
    gte_SetRotMatrix(gCameraMatrix);
    gte_SetTransMatrix(gCameraMatrix);
}
