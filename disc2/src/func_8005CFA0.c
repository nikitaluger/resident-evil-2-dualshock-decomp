/* identical to func_8005CFC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 *D_800CFDD0;
extern s32 D_800CFB94;
extern void *D_800A8374[];
extern void *D_800A8298[];
void func_8006034C(u8 *arg0);
void func_800177C0(u8 *arg0, s16 arg1);
void func_8003554C(u8 *arg0);
void func_80035698(u8 *arg0, s32 arg1);

void func_8005CFA0(register u8 *pEm) {
    u32 stop_mask;
    u32 flg;
    u32 Tv0[4];
    struct SVECTOR Sv0;

    (void)Tv0;
    (void)Sv0;
    func_8006034C(pEm);
    if (pEm == D_800CFDD0) {
        flg = D_800CFB94;
        stop_mask = 0x40000000;
    } else {
        flg = D_800CFB94;
        stop_mask = 0x20000000;
    }
    if ((flg & stop_mask) == 0) {
        ((void (*)(u8 *, s32, s32))D_800A8374[pEm[4]])(pEm, *(s32 *)(pEm + 0x108), *(s32 *)(pEm + 0x17C));
        func_800177C0(pEm, *(s16 *)(pEm + 0x76));
        ((void (*)(u8 *))D_800A8298[pEm[8]])(pEm);
        func_8003554C(pEm);
        if ((pEm[8] == 0x45) || (pEm[8] == 0x4F)) {
            func_80035698(pEm, 0x800);
        } else {
            func_80035698(pEm, 0x1000);
        }
    }
}
