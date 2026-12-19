extern s8 D_800D423B;
extern s8 D_800D424A;
extern s8 D_800D5C04;
extern void *D_800D449C;
extern void aotHikidashiMotion(void);
typedef struct {
    char pad[0xC];
    unsigned short mC;
    unsigned short mE;
} REC;
extern REC *D_800EAD94;
s32 func_80051C20(void) {
    REC *p;
    u16 *pe;
    u16 t;
    p = D_800EAD94;
    D_800D423B = (s8) p->mC;
    pe = (u16 *)((s8 *)p + 0xE);
    t = *pe;
    D_800D449C = (void *) aotHikidashiMotion;
    D_800D424A = 0;
    D_800D5C04 = t;
    return 0;
}
