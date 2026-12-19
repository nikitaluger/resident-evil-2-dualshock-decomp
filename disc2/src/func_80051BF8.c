/* identical to func_80051C20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_800D41F3;
extern s8 D_800D4202;
extern s8 D_800D5BBC;
extern void *D_800D4454;
extern void func_80051C3C(void);
typedef struct {
    char pad[0xC];
    unsigned short mC;
    unsigned short mE;
} REC;
extern REC *D_800EAD4C;
s32 func_80051BF8(void) {
    REC *p;
    u16 *pe;
    u16 t;
    p = D_800EAD4C;
    D_800D41F3 = (s8) p->mC;
    pe = (u16 *)((s8 *)p + 0xE);
    t = *pe;
    D_800D4454 = (void *) func_80051C3C;
    D_800D4202 = 0;
    D_800D5BBC = t;
    return 0;
}
