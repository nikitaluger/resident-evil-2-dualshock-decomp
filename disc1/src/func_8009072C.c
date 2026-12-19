typedef struct {
    s32 pad0[2];
    s32 (*func)(s32, s32 *, s32, s32);
    s32 pad0C[3];
    s32 f18;
} S_disp;

extern S_disp *pGpuJumpTable;
extern s32 D_800125D8;
extern s32 D_800B27B0;
extern s32 D_800B27B4;
extern s32 D_800B27B8;

void func_8009040C(s32 *arg0, void *arg1);

typedef struct { s16 x; s16 y; s16 w; s16 h; } RECT;

typedef struct { u8 pad00[0x14]; s32 f14; s32 f18; s32 xy0; s32 xy1; s32 xy2; } WORK;
extern WORK D_800B2794;

s32 func_8009072C(RECT *rect, s32 arg1, s32 arg2) {
    func_8009040C(&D_800125D8, rect);
    if (rect->w == 0) {
        return -1;
    }
    if (rect->h != 0) {
        D_800B2794.xy0 = *(s32 *)rect;
        D_800B2794.xy1 = (arg2 << 16) | (arg1 & 0xFFFF);
        D_800B2794.xy2 = *(s32 *)&rect->w;
        return pGpuJumpTable->func(pGpuJumpTable->f18, &D_800B2794.f14, 0x14, 0);
    }
    return -1;
}
