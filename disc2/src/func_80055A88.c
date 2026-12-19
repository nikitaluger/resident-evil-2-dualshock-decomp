/* identical to func_80055AB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct Sub80055AB0 {
    u8 pad0[0x38];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x30];
    u16 a;
    u16 b;
    u16 c;
} Sub80055AB0;

typedef struct Obj80055AB0 {
    u8 pad0[0x1C];
    s32 n;
    u8 pad1[0x134];
    Sub80055AB0 *sub;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 da;
    s16 db;
    s16 dc;
} Obj80055AB0;

s32 func_80055A88(Obj80055AB0 *o) {
    Sub80055AB0 *s = o->sub;
    s32 dx, dy, dz;

    dx = o->dx;
    dy = o->dy;
    dz = o->dz;
    s->x += dx;
    s->y += dy;
    s->z += dz;
    dx = o->da;
    dy = o->db;
    dz = o->dc;
    s->a += dx;
    s->b += dy;
    s->c += dz;
    o->n++;
    return 1;
}
