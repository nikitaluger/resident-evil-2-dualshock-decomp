/* identical to func_8008FEE0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void func_8008603C(void);
extern void func_80092F00(s8 *arg0, s8 arg1, s32 arg2);
extern s8 func_800929E0(s32 arg0);
extern void func_8009565C(s32 arg0);
extern void func_8009884C(void *arg0, void *arg1, void *arg2);

extern u8 D_800124C0[];
extern u8 D_800124E0[];
extern u8 D_800B2674[];
extern void *D_800B26B4;
extern void (*D_800B26B8)(void *, s32);
extern u8 D_800B26BC[];
extern u8 D_800B26BD;
extern u8 D_800B26BE;
extern s16 D_800B26C0;
extern s16 D_800B26C2;
extern s32 D_800B273C[];
extern s32 D_800B2750[];

typedef struct {
    u8 pad[0x34];
    s32 (*fn)(s32);
} D_800B26F8_t;

int func_8008FE98(s32 arg0) {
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
    func_8009884C(&D_800124C0, &D_800B2674, &D_800B26BC);
block_7:
    func_80092F00(&D_800B26BC[0], 0, 0x80);
    func_8008603C();
    func_8009565C((s32)D_800B26B4 & 0xFFFFFF);
    temp_v0 = func_800929E0(arg0);
    D_800B26BC[0] = temp_v0;
    D_800B26BD = 1;
    temp_v1 = *(s32 *)((u8 *)D_800B273C + (temp_v0 << 2));
    D_800B26C0 = temp_v1;
    D_800B26C2 = *(s32 *)((u8 *)D_800B2750 + (temp_v0 << 2));
    func_80092F00(&D_800B26BC[0x10], -1, 0x5C);
    func_80092F00(&D_800B26BC[0x6C], -1, 0x14);
    return D_800B26BC[0];
block_8:
    if (D_800B26BE >= 2) {
        D_800B26B8(&D_800124E0, arg0);
    }
    return ((D_800B26F8_t *)D_800B26B4)->fn(1);
}
