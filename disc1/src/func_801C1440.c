void drawAttenuatedMarker(s32 arg0, void *arg1);
void SetColorMatrix(void *arg0);

extern u8 D_801C4320[];
extern s32 gLightMatrix[];
extern s32 gColorMatrix[];
extern u8 func_801C382C;
extern u8 func_801C394C;
extern void (*func_801C3B50[])(void *, void *);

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

void func_801C1440(Arg *arg0) {
    Entry *entry;
    u8 *table2;
    s32 off;

    entry = (Entry *)(D_801C4320 + arg0->idx * 0x10);
    func_801C3B50[entry->f0](arg0, entry);
    entry->f8 = arg0->f38 + 0x4B0;
    entry->fA = arg0->f3C - 0x3E8;
    entry->fC = arg0->f40;
    drawAttenuatedMarker(arg0->f198 + 0x5C, arg0);
    table2 = (u8 *)&func_801C394C + 0x5C;
    SetColorMatrix(table2 + (arg0->idx << 5));
    *(Blk *)gLightMatrix = *(Blk *)((u8 *)&func_801C382C + 0xFC + (arg0->idx << 5));
    *(Blk *)gColorMatrix = *(Blk *)(table2 + (arg0->idx << 5));
}
