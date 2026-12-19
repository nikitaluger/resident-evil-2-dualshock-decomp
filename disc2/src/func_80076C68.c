/* identical to func_80076CB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC3;

extern MATRIX D_8009DB00;
extern MATRIX D_800DCB60;

s32 func_8008D2AC(s32 arg0);
void func_8008D8EC(MATRIX *arg0, MATRIX *arg1);
void func_8008D78C(MATRIX *arg0, VEC3 *arg1, s32 *arg2);

void func_80076C68(VEC3 *arg0, VEC3 *arg1) {
    MATRIX sp10;
    VEC3 sp30;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;
    s32 horiz;
    s32 sdy;
    s32 sh;

    D_800DCB60 = D_8009DB00;
    dx = arg1->x - arg0->x;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    len = func_8008D2AC(dx * dx + dy * dy + dz * dz);
    sdy = (dy << 12) / len;
    horiz = func_8008D2AC(dx * dx + dz * dz);
    sh = (horiz << 12) / len;

    sp10 = D_8009DB00;
    sp10.m[1][1] = (s16)sh;
    sp10.m[2][2] = (s16)sh;
    sp10.m[1][2] = (s16)-sdy;
    sp10.m[2][1] = (s16)sdy;
    func_8008D8EC(&D_800DCB60, &sp10);

    if (horiz != 0) {
        s32 sx;
        s32 sz;
        sz = (dz << 12) / horiz;
        sx = (dx << 12) / horiz;
        sp10 = D_8009DB00;
        sp10.m[0][0] = (s16)sz;
        sp10.m[2][2] = (s16)sz;
        sp10.m[0][2] = (s16)-sx;
        sp10.m[2][0] = (s16)sx;
        func_8008D8EC(&D_800DCB60, &sp10);
    }

    sp30.x = -arg0->x;
    sp30.y = -arg0->y;
    sp30.z = -arg0->z;
    func_8008D78C(&D_800DCB60, &sp30, &D_800DCB60.t[0]);
}
