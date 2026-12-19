extern void func_80086084(void);
extern void func_80092F48(s8 *arg0, s8 arg1, s32 arg2);
extern s8 func_80092A28(s32 arg0);
extern void func_800956A4(s32 arg0);
extern void biosA0Printf(void *arg0, void *arg1, void *arg2);

extern u8 D_800124C0[];
extern u8 D_800124E0[];
extern u8 D_800B26B8[];
extern void *D_800B26F8;
extern void (*D_800B26FC)(void *, s32);
extern u8 gGpuScreenInfo[];
extern u8 D_800B2701;
extern u8 D_800B2702;
extern s16 gGpuScreenW;
extern s16 gGpuScreenH;
extern s32 D_800B2780[];
extern s32 D_800B2794[];

typedef struct {
    u8 pad[0x34];
    s32 (*fn)(s32);
} D_800B26F8_t;

int func_8008FEE0(s32 arg0) {
    s32 temp_v1;
    u8 temp_v0;

    temp_v1 = arg0 & 7;
    if (temp_v1 == 3) goto block_6;
    if (temp_v1 >= 4) goto block_4;
    if (temp_v1 == 0) goto block_6;
    goto block_8;
block_4:
    if (temp_v1 == 5) goto block_7;
    goto block_8;
block_6:
    biosA0Printf(&D_800124C0, &D_800B26B8, &gGpuScreenInfo);
block_7:
    func_80092F48(&gGpuScreenInfo[0], 0, 0x80);
    func_80086084();
    func_800956A4((s32)D_800B26F8 & 0xFFFFFF);
    temp_v0 = func_80092A28(arg0);
    gGpuScreenInfo[0] = temp_v0;
    D_800B2701 = 1;
    temp_v1 = *(s32 *)((u8 *)D_800B2780 + (temp_v0 << 2));
    gGpuScreenW = temp_v1;
    gGpuScreenH = *(s32 *)((u8 *)D_800B2794 + (temp_v0 << 2));
    func_80092F48(&gGpuScreenInfo[0x10], -1, 0x5C);
    func_80092F48(&gGpuScreenInfo[0x6C], -1, 0x14);
    return gGpuScreenInfo[0];
block_8:
    if (D_800B2702 >= 2) {
        D_800B26FC(&D_800124E0, arg0);
    }
    return ((D_800B26F8_t *)D_800B26F8)->fn(1);
}
