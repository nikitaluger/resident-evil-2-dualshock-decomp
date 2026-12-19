typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

extern s32 checkEnemyWeaponHit(Vec32 *arg0, s16 arg1, void *arg2, s32 arg3);
extern void func_80021970(void);

typedef struct {
    u8 b[8];
} U8x8;

extern U8x8 D_80010910;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} EspWork;

extern EspWork *gEspCurrent;

void func_80020758(void) {
    Vec32 pos;
    U8x8 tmp;

    tmp = D_80010910;

    pos.x = gEspCurrent->unk34;
    pos.y = gEspCurrent->unk36 - 0x64;
    pos.z = gEspCurrent->unk38;

    if (checkEnemyWeaponHit(&pos, gEspCurrent->unk22, &tmp, 0x2002000A) != 0) {
        func_80021970();
    }
}
