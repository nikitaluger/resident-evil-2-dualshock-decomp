/* identical to func_80045C10 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CFBAB;
extern u8 D_800CFDCC[];

typedef struct Entity {
    /* 0x000 */ s32 flags;
    /* 0x004 */ u8 pad04[0x34];
    /* 0x038 */ s32 x;
    /* 0x03C */ u8 pad3C[4];
    /* 0x040 */ s32 z;
    /* 0x044 */ u8 pad44[0x40];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[4];
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ u8 pad90[0x7E];
    /* 0x10E */ u16 unk10E;
    /* 0x110 */ u8 pad110[0x46];
    /* 0x156 */ s16 unk156;
    /* 0x158 */ u8 pad158[0x40];
    /* 0x198 */ s32 unk198;
    /* 0x19C */ u8 pad19C[0x18];
    /* 0x1B4 */ struct Entity *unk1B4;
    /* 0x1B8 */ u8 pad1B8[9];
    /* 0x1C1 */ u8 unk1C1;
} Entity;

s32 func_80015614(void *, s32, s32, s32);
s32 func_80050830(s32, s32 *, s32, s32);

void func_80045BE8(Entity *arg0) {
    s32 sp10[3];
    Entity *cur;
    s32 i;
    s32 n;
    s32 cnt;
    s32 last;
    s32 prev;
    s32 n0;
    s32 fp;
    Entity **p;
    u8 *base;

    i = 2;
    n = D_800CFBAB;
    cnt = 0;
    last = 0;
    prev = 0;
    n0 = n;
    if (n == 0)
        goto block_21;
    cur = *(Entity **)(D_800CFDCC + i * 4);
    if (!(cur->flags & 1))
        goto loop_3;
    cnt = 1;
    goto block_6;
loop_3:
    i++;
    if (n == 0)
        goto block_7;
    cur = *(Entity **)(D_800CFDCC + i * 4);
    if (!(cur->flags & 1))
        goto loop_3;
    cnt++;
block_6:
    do { n--; } while (0);
    if (arg0->unk1B4 != cur)
        goto loop_3;
block_7:
    fp = i;
    i = fp + 1;
    if (n0 != cnt)
        goto block_9;
    i = 2;
block_9:
    n = n0;
    base = D_800CFDCC;
    p = (Entity **)(base + i * 4);
loop_10:
    cur = *p;
    if (!(cur->flags & 1))
        goto block_16;
    sp10[0] = cur->unk84;
    sp10[1] = *(s32 *)(((arg0->unk1C1 * 0xAC) + cur->unk198) + 0x60);
    sp10[2] = cur->unk8C;
    n--;
    if (cur->unk156 < 0)
        goto block_16;
    if (func_80015614(arg0, cur->x, cur->z, 0x400) != 0)
        goto block_16;
    if (func_80050830(arg0->unk198 + (arg0->unk1C1 * 0xAC) + 0x5C, sp10, 0x80, 1) != 0)
        goto block_16;
    if (cur->unk10E & 0xC000)
        goto block_16;
    prev = last;
    last = i;
block_16:
    if (p == *(Entity ***)(base - 0x1AE0)) {
        p = (Entity **)(base + 8);
        i = 2;
    } else {
        p++;
        i++;
    }
    if (n != 0)
        goto loop_10;
    if (last == 0) {
block_21:
        arg0->unk1B4 = arg0;
    } else {
        if (fp == last && prev != 0)
            last = prev;
        arg0->unk1B4 = *(Entity **)(D_800CFDCC + last * 4);
    }
}
