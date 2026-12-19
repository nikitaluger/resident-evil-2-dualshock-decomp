/* adapted from similar verified C in func_801C1440 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_801C1798(s32 arg0, void *arg1);
void func_8008DD4C(void *arg0);

extern u8 D_801C4320[];
extern s32 D_8009DB20[];
extern s32 D_8009DB40[];
extern u8 D_801C382C;
extern u8 D_801C394C;
extern void (*D_801C3B50[])(void *, void *);

typedef struct { s32 w[8]; } Blk;

typedef struct {
    u8 pad0[4];
    u8 idx;
    u8 pad5[0x33];
    s32 f38;
    s32 f3C;
    s32 f40;
    u8 pad44[0x154];
    s32 f198;
} Arg;

typedef struct {
    s32 f0;
    u8 pad4[4];
    s16 f8;
    s16 fA;
    s16 fC;
    u8 padE[2];
} Entry;

void ovl_select_func_801C1440(Arg *arg0) {
    Entry *entry;
    u8 *table2;
    s32 off;

    entry = (Entry *)(D_801C4320 + arg0->idx * 0x10);
    D_801C3B50[entry->f0](arg0, entry);
    entry->f8 = arg0->f38 + 0x4B0;
    entry->fA = arg0->f3C - 0x3E8;
    entry->fC = arg0->f40;
    func_801C1798(arg0->f198 + 0x5C, arg0);
    table2 = (u8 *)&D_801C394C + 0x5C;
    func_8008DD4C(table2 + (arg0->idx << 5));
    *(Blk *)D_8009DB20 = *(Blk *)((u8 *)&D_801C382C + 0xFC + (arg0->idx << 5));
    *(Blk *)D_8009DB40 = *(Blk *)(table2 + (arg0->idx << 5));
}
