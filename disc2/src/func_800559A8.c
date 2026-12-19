/* identical to func_800559D0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct P800559D0 {
    u8 pad0[2];
    s8 idx;
    s8 kind;
    u16 val;
} P800559D0;

typedef struct S800559D0 {
    u8 pad0[0x198];
    u8 *ptr;
} S800559D0;

s32 func_800559A8(u8 *arg0) {
    P800559D0 *p = *(P800559D0 **)(arg0 + 0x1C);
    S800559D0 *s = *(S800559D0 **)(arg0 + 0x154);
    u8 *dst = s->ptr + p->idx * 0xAC;
    u16 v = p->val;

    switch (p->kind) {
    case 2:
        *(u16 *)(dst + 0x0) = v;
        break;
    case 3:
        *(u16 *)(dst + 0x2) = v;
        break;
    case 0:
        *(u16 *)(dst + 0x70) = v;
        break;
    case 1:
        *(u8 *)(dst + 0x72) = v;
        break;
    case 4:
        *(u16 *)(dst + 0x68) = v;
        break;
    case 5:
        *(u16 *)(dst + 0x6A) = v;
        break;
    case 6:
        *(u16 *)(dst + 0x6C) = v;
        break;
    }
    *(s32 *)(arg0 + 0x1C) += 6;
    return 1;
}
