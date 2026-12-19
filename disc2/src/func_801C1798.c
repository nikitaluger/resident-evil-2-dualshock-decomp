/* identical to func_801C1798 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;

typedef struct {
    u8 pad0[4];
    u8 idx;
} ARG;

typedef struct {
    /* 0x00 */ s32 f0;
    /* 0x04 */ u8 u4;
    /* 0x05 */ u8 u5;
    /* 0x06 */ u8 u6;
    /* 0x07 */ u8 u7;
    /* 0x08 */ s16 f8;
    /* 0x0A */ s16 fA;
    /* 0x0C */ s16 fC;
    /* 0x0E */ u16 fE;
} ENTRY;

extern u8 D_801C4320[];

void func_801C1968(s32 arg0, s32 arg1, u8 *arg2);
s32 func_8008D2AC(s32 arg0);
void func_8008DD9C(s32 arg0, s32 arg1, s32 arg2);

void func_801C1798(VEC *pos, ARG *arg) {
    ENTRY *entry;
    s32 sp10[3];
    s8 sp20[3];
    s32 d0;
    s32 d1;
    s32 d2;
    s32 r;
    u16 rad;

    entry = (ENTRY *)(D_801C4320 + arg->idx * 0x10);
    d0 = (pos->x - entry->f8) >> 4;
    sp10[0] = d0;
    d1 = (pos->y - entry->fA) >> 4;
    sp10[1] = d1;
    d2 = (pos->z - entry->fC) >> 4;
    sp10[2] = d2;
    r = (entry->fE >> 4) - func_8008D2AC(d0 * d0 + d2 * d2);
    if (r < 0) {
        r = 0;
    }
    if (entry->fE != 0) {
        sp20[0] = (s8)((s32)entry->u5 * r / (s32)(entry->fE >> 4));
        sp20[1] = (s8)((s32)entry->u6 * r / (s32)(entry->fE >> 4));
        sp20[2] = (s8)((s32)entry->u7 * r / (s32)(entry->fE >> 4));
    } else {
        *(s32 *)sp20 = 0;
    }
    func_801C1968(arg->idx, (s32)sp10, (u8 *)sp20);
    func_8008DD9C(0x40, 0x40, 0x40);
}
