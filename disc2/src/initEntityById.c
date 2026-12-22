/* identical to func_8005D3CC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S198 {
    u8 pad0[0x5F8];
    s16 f5F8;
    s16 f5FA;
    s16 f5FC;
    s16 f5FE;
    s16 f600;
    s16 f602;
} S198;

typedef struct S_8005D3CC {
    u8 pad0[4];
    union {
        s32 w04;
        struct {
            u8 b04;
            s8 b05;
            u16 b06;
        } b;
    } u04;
    u8 unk_08;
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
    u16 unk_10E;
    u8 pad110[0x3C];
    s32 unk_14C;
    u8 pad150[6];
    s16 unk_156;
    u8 pad158[0xA];
    s16 unk_162;
    u8 pad164[0x34];
    S198 *unk_198;
    u8 pad19C[0x18];
    struct S_8005D3CC *unk_1B4;
    struct S_8005D3CC *unk_1B8;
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
    u16 unk_1DE;
    u8 pad1E0[8];
    s32 unk_1E8;
} S_8005D3CC;

extern u16 gEntityInitFlagsTable[];
extern u16 gEntityInitSizeTable[];
extern s16 gEntityInitParamTable[];
extern s32 gGameStatusFlag[];
extern void (*gEntityInitDispatchTable[])(S_8005D3CC *);

void *memcpy(void *dst, const void *src, u32 n);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void allocShadowWork(u32 *pK, u32 Off, u32 Half, u32 Color, void *pPos);

/**
 * Initializes an entity by ID: loads per-ID setup tables, resets runtime fields, configures default
 * size/animation parameters, applies special-case flags, then dispatches to the type-specific initializer.
 */
void initEntityById(S_8005D3CC *entity, void *animData, void *frameData) {
    u16 buf1[0x1C];
    u16 buf2[0x38];
    s16 buf3[0x38];
    S198 *tmp198;
    u16 tmp10E;

    memcpy(buf1, gEntityInitFlagsTable, 0x38);
    memcpy(buf2, gEntityInitSizeTable, 0x70);
    memcpy(buf3, gEntityInitParamTable, 0x70);
    entity->u04.w04 = 1;
    entity->unk_1DE = buf1[entity->unk_08 - 0x40];
    entity->unk_1D0 = 0;
    entity->unk_1CC = 0;
    entity->unk_1DC = 0;
    entity->unk_1C8 = 0;
    entity->unk_1D3 = 0;
    entity->unk_1B4 = entity;
    entity->unk_1B8 = entity;
    entity->unk_14C = 0;
    advanceAnimationFrame((u8 *)entity, (u32)animData, (u32)frameData, 0x100);
    if (entity->unk_08 != 0x4B) {
        tmp198 = entity->unk_198;
        entity->unk_1C1 = 8;
        entity->unk_1C0 = 0;
        tmp198->f5FC = 0x60;
        tmp198->f5FE = 0x60;
        tmp198->f600 = 0x200;
        tmp198->f5F8 = 0;
        tmp198->f5FA = 0;
        tmp198->f602 = 0x138;
        entity->unk_1C0 |= 0x92;
    }
    entity->unk_1E8 = 1;
    entity->unk_94 = 0;
    entity->unk_98 = -buf2[entity->unk_08 - 0x40] * 18;
    entity->unk_96 = 0;
    entity->unk_9A = buf2[entity->unk_08 - 0x40 + 0x1C];
    entity->unk_9E = buf2[entity->unk_08 - 0x40] * 18;
    entity->unk_9C = buf2[entity->unk_08 - 0x40 + 0x1C];
    entity->unk_90 = buf2[entity->unk_08 - 0x40 + 0x1C];
    entity->unk_92 = buf2[entity->unk_08 - 0x40 + 0x1C];
    allocShadowWork((u32 *)((u8 *)entity + 0x16C), 0, buf3[entity->unk_08 - 0x40] | (buf3[entity->unk_08 - 0x40 + 0x1C] << 16), 0, (void *)((u8 *)entity->unk_198 + 0x5C));
    tmp10E = entity->unk_10E;
    entity->unk_10E = tmp10E | 0x1000;
    if (entity->unk_10E & 0x400) {
        gGameStatusFlag[0] |= 0x10000000;
        entity->unk_10E &= 0xEFFF;
    } else {
        entity->unk_10E = tmp10E | 0x5000;
        entity->unk_156 = -1;
        entity->unk_162 = -1;
        if (entity->unk_08 == 0x41 || entity->unk_08 == 0x43 || entity->unk_08 == 0x45 || entity->unk_08 == 0x4F) {
            gGameStatusFlag[0] &= 0xEFFFFFFF;
        }
    }
    if (entity->unk_10E & 0x4000) {
        entity->u04.b.b04 = 4;
        entity->u04.b.b05 = 6;
    }
    gEntityInitDispatchTable[entity->unk_08](entity);
}
