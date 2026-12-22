typedef struct ObjState {
    u8 pad0[0x38];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x30];
    u16 a;
    u16 b;
    u16 c;
} ObjState;

typedef struct SceneObject {
    u8 pad0[0x1C];
    s32 n;
    u8 pad1[0x134];
    ObjState *sub;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 da;
    s16 db;
    s16 dc;
} SceneObject;

s32 advanceSceneObjectState(SceneObject *pObj) {
    ObjState *pState = pObj->sub;
    s32 deltaX, deltaY, deltaZ;

    deltaX = pObj->dx;
    deltaY = pObj->dy;
    deltaZ = pObj->dz;
    pState->x += deltaX;
    pState->y += deltaY;
    pState->z += deltaZ;
    deltaX = pObj->da;
    deltaY = pObj->db;
    deltaZ = pObj->dc;
    pState->a += deltaX;
    pState->b += deltaY;
    pState->c += deltaZ;
    pObj->n++;
    return 1;
}
