/* identical to func_801C1AFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800CFDCC[];
extern u8 D_800CE330[];
typedef struct { s32 w[8]; } Blk;
typedef struct { s32 *f0; u8 pad04[0x20]; Blk blk; u8 pad44[0x154]; s32 f198; } Entry;
typedef struct { s32 *f0; u8 pad04[0x18E8]; Blk blk; u8 pad190C[0x154]; s32 f1A60; } Base;
void ovl_select_func_801C1440(Entry *e);
void func_801C13F8(Entry *e);
void func_80077654(void);
void func_80077690(void);
void func_801C1A58(Entry *e, s32 a1, s32 a2, s32 *a3);
void func_801C0C34(void);
void func_801C1AFC(void) {
    Entry *p;
    Base *b;
    u32 i;
    p = (Entry *)D_800CFDCC[0];
    i = 0;
    b = (Base *)((u8 *)D_800CFDCC - 0x1AE4);
    for (; i < 4; i++) {
        b->f0 = (s32 *)p;
        ovl_select_func_801C1440(p);
        b->f1A60 = p->f198;
        b->blk = p->blk;
        func_801C13F8(p);
        func_80077654();
        func_801C1A58(p, p->f198, p->f0, &p->blk.w[5]);
        func_80077690();
        p = (Entry *)((u8 *)p + 0x248);
    }
    func_801C0C34();
}
