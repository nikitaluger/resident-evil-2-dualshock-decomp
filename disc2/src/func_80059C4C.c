/* identical to func_80059C74 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800594A0(s32, s32);
s16 func_80085320(s32, s16, s32);
s16 func_80085D88(s16);
s32 func_80012FB8(u16, s32, s32, void *);
s32 func_800132B0(u16, s32, s32, s8, void *);
void func_80029C94(void);
void func_80031FB0(s32);
void func_800796E0(s32);
void func_80084E78(s8);
extern s32 D_80011578;
extern s32 D_80011590;
extern u16 D_800A80D4[];
extern u16 D_800A80FC[];
extern s8 D_800D4C01[];
extern u8 * volatile D_800D755C;
extern s32 D_800E2A3C;
extern u8 D_801FA9F8[];

typedef struct {
    u8 pad0[0xC];
    s32 fsize;
    u8 pad10[2];
    u16 ps;
} VabHdr;

void func_80059C4C(u8 arms_type_no) {
    s16 sts;
    u32 cd_ret;
    s32 vab_off;
    u32 VbSize;
    u8 *pData;
    VabHdr *pVab;
    s32 retry_cnt;

    D_800E2A3C = 1;
    retry_cnt = 0;
retry:
    func_80031FB0(1);
    func_800796E0(0);
    if ((s8) D_800D4C01[0] != -1) {
        func_80084E78((s8) D_800D4C01[0]);
        D_800D4C01[0] = -1;
    }
    pData = (u8 *) 0x801FAA00;
    vab_off = *(s32 *) (func_80012FB8(D_800A80D4[arms_type_no], (s32) pData, 1, &D_80011578) + 0x801FA9F8);
    D_800D755C = (u8 *) (pData + vab_off);
    pVab = (VabHdr *) D_800D755C;
    VbSize = pVab->fsize;
    VbSize -= 0xA10 + ((u32) pVab->ps << 9);
    VbSize &= 0xFFFFFFF0;
    if (36000 < VbSize) {
        VbSize = 0x96;
        do {
            func_80031FB0(1);
            VbSize--;
        } while (VbSize != 0);
        return;
    }
    do {
        func_80031FB0(1);
        sts = func_80085D88(0);
    } while (sts == 0);
    sts = func_80085320((s32) D_800D755C, 1, 0xB7A0);
    D_800D4C01[0] = (s8) sts;
    if ((s32) (s8) D_800D4C01[0] == -1) {
        retry_cnt++;
        func_800594A0(1, 0);
        if (retry_cnt == 8) {
            func_80031FB0(1);
            return;
        }
        goto retry;
    }
    retry_cnt = 0;
    cd_ret = func_800132B0(D_800A80FC[arms_type_no], 0, 0x801BFA14, (s8) D_800D4C01[0], &D_80011590);
    if (cd_ret != 0xFFFFFFFF) {
        func_80029C94();
        func_80031FB0(1);
        D_800E2A3C = 0;
        return;
    }
    goto retry;
}
