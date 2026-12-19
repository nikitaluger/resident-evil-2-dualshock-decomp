extern s32 *D_800CFE14[];
extern u8 D_800CE330[];
typedef struct { s32 w[8]; } Blk;
typedef struct { s32 *f0; u8 pad04[0x20]; Blk blk; u8 pad44[0x154]; s32 f198; } Entry;
typedef struct { s32 *f0; u8 pad04[0x18E8]; Blk blk; u8 pad190C[0x154]; s32 f1A60; } Base;
void drawSelectMenuEntry(Entry *e);
void func_801C13F8(Entry *e);
void func_8007769C(void);
void func_800776D8(void);
void func_801C1A58(Entry *e, s32 a1, s32 a2, s32 *a3);
void drawSelectMenuSprites(void);
void func_801C1AFC(void) {
    Entry *p;
    Base *b;
    u32 i;
    p = (Entry *)D_800CFE14[0];
    i = 0;
    b = (Base *)((u8 *)D_800CFE14 - 0x1AE4);
    for (; i < 4; i++) {
        b->f0 = (s32 *)p;
        drawSelectMenuEntry(p);
        b->f1A60 = p->f198;
        b->blk = p->blk;
        func_801C13F8(p);
        func_8007769C();
        func_801C1A58(p, p->f198, p->f0, &p->blk.w[5]);
        func_800776D8();
        p = (Entry *)((u8 *)p + 0x248);
    }
    drawSelectMenuSprites();
}
