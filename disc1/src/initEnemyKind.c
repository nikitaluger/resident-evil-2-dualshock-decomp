typedef struct EmModel {
    u8 pad0[0x5F8];
    s16 f5F8;
    s16 f5FA;
    s16 f5FC;
    s16 f5FE;
    s16 f600;
    s16 f602;
} EmModel;

typedef struct EnemyEntity {
    u8 pad0[4];
    union {
        s32 w04;
        struct {
            u8 b04;
            s8 b05;
            u16 b06;
        } b;
    } u04;
    u8 id;
    u8 pad09[0x87];
    s16 unk_90;
    s16 unk_92;
    s16 unk_94;
    s16 unk_96;
    s16 unk_98;
    s16 unk_9A;
    s16 unk_9C;
    s16 unk_9E;
    u8 padA0[0x6E];
    u16 statusFlg;
    u8 pad110[0x3C];
    s32 motionSeqIdx;
    u8 pad150[6];
    s16 shadowOfs;
    u8 pad158[0xA];
    s16 shadowOfs2;
    u8 pad164[0x8];
    u32 kageWork;
    u8 pad170[0x28];
    EmModel *pModel;
    u8 pad19C[0x18];
    struct EnemyEntity *pLink;
    struct EnemyEntity *pLink2;
    u8 pad1BC[4];
    u8 unk_1C0;
    s8 unk_1C1;
    u8 pad1C2[6];
    s16 unk_1C8;
    u8 pad1CA[2];
    s16 unk_1CC;
    u8 pad1CE[2];
    s16 unk_1D0;
    u8 pad1D2[1];
    s8 unk_1D3;
    u8 pad1D4[8];
    s16 unk_1DC;
    u16 typeParam;
    u8 pad1E0[8];
    s32 unk_1E8;
} EnemyEntity;

extern u16 D_80011620[];
extern u16 D_80011658[];
extern s16 D_800116C8[];
extern s32 gGameStatusFlags[];
extern void (*gEnemyInitHandlers[])(EnemyEntity *);

void *memcpy(void *dst, const void *src, u32 n);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void setKageWork(u32 *pK, u32 Off, u32 Half, u32 Color, void *pPos);

/**
 * Initializes a common enemy/object entity by type ID.
 *
 * Copies per-type parameter tables, resets runtime fields, starts the default
 * motion sequence, sets up shadow/model defaults, applies status flags, then
 * dispatches to the type-specific initializer in gEnemyInitHandlers.
 */
void initEnemyKind(EnemyEntity *ent, void *arg1, void *arg2) {
    u16 typeTable[0x1C];
    u16 sizeTable[0x38];
    s16 shadowTable[0x38];
    EmModel *model;
    u16 status;

    memcpy(typeTable, D_80011620, 0x38);
    memcpy(sizeTable, D_80011658, 0x70);
    memcpy(shadowTable, D_800116C8, 0x70);
    ent->u04.w04 = 1;
    ent->typeParam = typeTable[ent->id - 0x40];
    ent->unk_1D0 = 0;
    ent->unk_1CC = 0;
    ent->unk_1DC = 0;
    ent->unk_1C8 = 0;
    ent->unk_1D3 = 0;
    ent->pLink = ent;
    ent->pLink2 = ent;
    ent->motionSeqIdx = 0;
    updateMotionSequence((u8 *)ent, (u32)arg1, (u32)arg2, 0x100);
    if (ent->id != 0x4B) {
        model = ent->pModel;
        ent->unk_1C1 = 8;
        ent->unk_1C0 = 0;
        model->f5FC = 0x60;
        model->f5FE = 0x60;
        model->f600 = 0x200;
        model->f5F8 = 0;
        model->f5FA = 0;
        model->f602 = 0x138;
        ent->unk_1C0 |= 0x92;
    }
    ent->unk_1E8 = 1;
    ent->unk_94 = 0;
    ent->unk_98 = -sizeTable[ent->id - 0x40] * 18;
    ent->unk_96 = 0;
    ent->unk_9A = sizeTable[ent->id - 0x40 + 0x1C];
    ent->unk_9E = sizeTable[ent->id - 0x40] * 18;
    ent->unk_9C = sizeTable[ent->id - 0x40 + 0x1C];
    ent->unk_90 = sizeTable[ent->id - 0x40 + 0x1C];
    ent->unk_92 = sizeTable[ent->id - 0x40 + 0x1C];
    setKageWork(&ent->kageWork, 0, shadowTable[ent->id - 0x40] | (shadowTable[ent->id - 0x40 + 0x1C] << 16), 0, (void *)((u8 *)ent->pModel + 0x5C));
    status = ent->statusFlg;
    ent->statusFlg = status | 0x1000;
    if (ent->statusFlg & 0x400) {
        gGameStatusFlags[0] |= 0x10000000;
        ent->statusFlg &= 0xEFFF;
    } else {
        ent->statusFlg = status | 0x5000;
        ent->shadowOfs = -1;
        ent->shadowOfs2 = -1;
        if (ent->id == 0x41 || ent->id == 0x43 || ent->id == 0x45 || ent->id == 0x4F) {
            gGameStatusFlags[0] &= 0xEFFFFFFF;
        }
    }
    if (ent->statusFlg & 0x4000) {
        ent->u04.b.b04 = 4;
        ent->u04.b.b05 = 6;
    }
    gEnemyInitHandlers[ent->id](ent);
}
