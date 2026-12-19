/* identical to func_8001A644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 func_800504B4(s32 *pM);
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC3;

typedef struct {
    u8 pad00[0x38];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    u8 pad44[0x32];
    s16 unk76;
    u8 pad78[8];
    s32 *unk80;
} Enemy;

extern SVECTOR D_8001088C;
extern void *D_80010894[];

s32 func_800154AC(s32, s32, s32, s32);
void func_800773A4(s16, s32 *, s32 *, s32 *);
u32 func_800504B4(s32 *);

void func_8001A644(Enemy *arg0, VEC3 *arg1, s16 arg2) {
    SVECTOR sv;
    s32 s0;
    u32 axis;
    s32 a;
    s32 t;

    sv = D_8001088C;
    func_800773A4(arg0->unk76, arg0->unk80, (s32 *)&sv, (s32 *)&sv);
    axis = func_800504B4(arg0->unk80);
    switch (axis) {
    case 0:
        s0 = func_800154AC(arg0->unk38, arg0->unk40, arg1->x, arg1->z);
        s0 -= func_800154AC(0, 0, sv.vx, sv.vz);
        break;
    case 1:
        s0 = func_800154AC(arg0->unk38, arg0->unk40, arg1->x, arg1->z);
        s0 = -s0;
        s0 += func_800154AC(0, 0, sv.vx, sv.vz);
        break;
    case 2:
        s0 = func_800154AC(arg0->unk40, arg0->unk3C, arg1->z, arg1->y);
        s0 -= func_800154AC(0, 0, sv.vz, sv.vy);
        break;
    case 3:
        s0 = func_800154AC(arg0->unk40, arg0->unk3C, arg1->z, arg1->y);
        s0 = -s0;
        s0 += func_800154AC(0, 0, sv.vz, sv.vy);
        break;
    case 4:
        s0 = func_800154AC(arg0->unk3C, arg0->unk38, arg1->y, arg1->x);
        s0 -= func_800154AC(0, 0, sv.vy, sv.vx);
        break;
    case 5:
        s0 = func_800154AC(arg0->unk3C, arg0->unk38, arg1->y, arg1->x);
        s0 = -s0;
        s0 += func_800154AC(0, 0, sv.vy, sv.vx);
        break;
    }
    a = (s16)arg2;
    t = (s0 + a) & 0xFFF;
    if (t < (a << 1)) {
        goto done;
    }
    if (t < 0x801) {
        arg0->unk76 = arg0->unk76 + arg2;
    } else {
        arg0->unk76 = arg0->unk76 - arg2;
    }
done:
    ;
}
