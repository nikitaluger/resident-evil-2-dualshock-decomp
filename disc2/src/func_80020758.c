/* identical to func_80020758 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

extern s32 func_80047098(Vec32 *arg0, s16 arg1, void *arg2, s32 arg3);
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

extern EspWork *D_800DCB88;

void func_80020758(void) {
    Vec32 pos;
    U8x8 tmp;

    tmp = D_80010910;

    pos.x = D_800DCB88->unk34;
    pos.y = D_800DCB88->unk36 - 0x64;
    pos.z = D_800DCB88->unk38;

    if (func_80047098(&pos, D_800DCB88->unk22, &tmp, 0x2002000A) != 0) {
        func_80021970();
    }
}
