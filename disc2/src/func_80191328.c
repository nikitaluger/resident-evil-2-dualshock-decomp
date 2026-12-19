/* adapted from similar verified C in func_80191328 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_80191328;

typedef struct {
    s32 unk;
    Vec3_80191328 eye;
    Vec3_80191328 tgt;
} Work_80191328;

typedef struct {
    u8 pad0[0x16];
    s16 mode;
    s16 index;
} Mode_80191328;

typedef struct {
    s16 f00;
    u16 f02;
    s32 f04;
    Work_80191328 work;
    s32 f24;
    s32 cnt;
    s16 ang;
    u16 angStep;
    s32 dec;
    u8 flag;
    u8 f35;
    u16 f36;
    s32 f38;
    Mode_80191328 *modePtr;
} State_80191328;

typedef struct {
    u8 pad0[0x1B4];
    State_80191328 s;
} Global_80191328;

typedef struct {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} EntPos_80191328;

typedef struct {
    u8 pad0[0x198];
    s32 *base;
} Holder_80191328;

extern Global_80191328 D_801936BC;
extern s32 *D_800CFD48;
extern Holder_80191328 *D_800CFD64;
extern Holder_80191328 *D_800CFDD0;
extern s32 D_800DCB60[];

s32 func_8008CC7C(s32 arg0);
s32 func_8008CD48(s32 arg0);
void func_80076C68(Vec3_80191328 *arg0, Vec3_80191328 *arg1);
void func_8008DDDC(s32 arg0);

void func_80191328(void) {
    State_80191328 *s;
    Work_80191328 *w;
    EntPos_80191328 *target;

    s = &D_801936BC.s;
    w = &s->work;
    s->cnt -= s->dec;
    switch (s->modePtr->mode) {
    case 0:
        if ((s->flag & 1) == 0) {
            target = (EntPos_80191328 *)((s8 *)D_800CFD48 + s->modePtr->index * 172 + 0x48);
        } else {
            target = (EntPos_80191328 *)((s8 *)D_800CFDD0->base + s->modePtr->index * 172 + 0x48);
        }
        break;
    case 1:
        target = (EntPos_80191328 *)((s8 *)D_800CFD64->base + s->modePtr->index * 172 + 0x48);
        break;
    default:
        break;
    }
    w->eye.y -= s->f00;
    s->f00 = s->f00 + s->f36;
    w->eye.x = target->x + ((s->cnt * func_8008CD48(s->ang)) >> 12);
    w->eye.z = target->z - ((s->cnt * func_8008CC7C(s->ang)) >> 12);
    s->ang = (s->ang - s->angStep) & 0xFFF;
    w->tgt.x += (target->x - w->tgt.x) / 30;
    w->tgt.z += (target->z - w->tgt.z) / 30;
    { s32 ty = w->tgt.y + 0x12C; w->tgt.y += (target->y - ty) / 5; }
    func_80076C68(&w->eye, &w->tgt);
    func_8008DDDC(0xD0);
    gte_SetRotMatrix(D_800DCB60);
    gte_SetTransMatrix(D_800DCB60);
}
