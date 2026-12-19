typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct DieDemoCameraWork {
    s32 unk;
    Vec3 eye;
    Vec3 target;
} DieDemoCameraWork;

typedef struct DieDemoCut {
    u8 pad0[0x16];
    s16 mode;
    s16 index;
} DieDemoCut;

typedef struct DieDemoState {
    s16 f00;
    u16 f02;
    s32 f04;
    DieDemoCameraWork work;
    s32 f24;
    s32 cnt;
    s16 ang;
    u16 angStep;
    s32 dec;
    u8 flag;
    u8 f35;
    u16 f36;
    s32 f38;
    DieDemoCut *cut;
} DieDemoState;

typedef struct DieDemoGlobal {
    u8 pad0[0x1B4];
    DieDemoState s;
} DieDemoGlobal;

typedef struct EntityPos {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} EntityPos;

typedef struct EntityHolder {
    u8 pad0[0x198];
    s32 *base;
} EntityHolder;

extern DieDemoGlobal dieDemo;
extern s32 *D_800CFD90;
extern EntityHolder *pPlayerEnemy;
extern EntityHolder *D_800CFE18;
extern s32 GsWSMATRIX[];

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void setLookAtViewMatrix(Vec3 *arg0, Vec3 *arg1);
void setGeomScreen(s32 arg0);

/**
 * Updates the death-demo camera each frame, orbiting around the selected entity target and easing the
 * look-at point before applying the view and GTE matrices.
 */
void updateDieDemoCamera(void) {
    DieDemoState *s;
    DieDemoCameraWork *w;
    EntityPos *targetPos;

    s = &dieDemo.s;
    w = &s->work;
    s->cnt -= s->dec;
    switch (s->cut->mode) {
    case 0:
        if ((s->flag & 1) == 0) {
            targetPos = (EntityPos *)((s8 *)D_800CFD90 + s->cut->index * 172 + 0x48);
        } else {
            targetPos = (EntityPos *)((s8 *)D_800CFE18->base + s->cut->index * 172 + 0x48);
        }
        break;
    case 1:
        targetPos = (EntityPos *)((s8 *)pPlayerEnemy->base + s->cut->index * 172 + 0x48);
        break;
    default:
        break;
    }
    w->eye.y -= s->f00;
    s->f00 = s->f00 + s->f36;
    w->eye.x = targetPos->x + ((s->cnt * rcos(s->ang)) >> 12);
    w->eye.z = targetPos->z - ((s->cnt * rsin(s->ang)) >> 12);
    s->ang = (s->ang - s->angStep) & 0xFFF;
    w->target.x += (targetPos->x - w->target.x) / 30;
    w->target.z += (targetPos->z - w->target.z) / 30;
    { s32 ty = w->target.y + 0x12C; w->target.y += (targetPos->y - ty) / 5; }
    setLookAtViewMatrix(&w->eye, &w->target);
    setGeomScreen(0xD0);
    gte_SetRotMatrix(GsWSMATRIX);
    gte_SetTransMatrix(GsWSMATRIX);
}
