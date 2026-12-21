/* adapted from similar verified C in setupDiedemoCutState in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* Sets up one diedemo camera cut state: writes the camera's eye position,
 * color, orientation and timing fields for the cut at the current view index,
 * using the enemy parts table position as the target. */
typedef struct {
    u8 pad0[1];
    s8 f1;
    u8 pad2[2];
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[3];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[2];
    s16 f26;
} Unk80190D7C; /* size 0x28 */

typedef struct {
    u8 pad0[0x2C];
    Unk80190D7C *unk2C;
} UnkD800CE324;

typedef struct {
    u8 pad0[0x5C];
    s32 f5C;
    s32 f60;
    s32 f64;
} UnkD800CFD90;

extern UnkD800CE324 *gRoomWork;
extern UnkD800CFD90 *gPartsTable;
extern s16 gViewIndex;
extern s32 gDiedemoCamera[];
extern s32 gDiedemoTargetY;

void setupDiedemoCutState(void) {
    Unk80190D7C *p;
    UnkD800CFD90 *q;
    s32 tmp;
    s32 tmp2;

    p = &gRoomWork->unk2C[gViewIndex];
    q = gPartsTable;

    p->f1C = gDiedemoCamera[0x73] + 0x1F4;
    do { p->f1E = gDiedemoTargetY + 0xBB8;
    tmp2 = gDiedemoCamera[0x75];
    p->fA = 0x84;
    p->fB = 0x84;
    p->fC = 0x84;
    p->f26 = 0x1F40;
    p->f20 = tmp2 + 0x1F4;
    p->f10 = q->f5C;
    p->f12 = q->f60 - 0x12C;
    tmp = q->f64; } while (0);
    p->f4 = 0x78;
    p->f5 = 0x78;
    p->f6 = 0x78;
    p->f22 = 0xFA0;
    p->f1 = 0;
    p->f7 = 0;
    p->f8 = 0;
    p->f9 = 0;
    p->f14 = tmp;
}
