/* identical to func_8003F428 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
void func_800152C8(void *, s32);
void func_80015E7C(u8 *, u8 *, u8 *, u32);
u32 func_8002959C(u8 *, u32, u32, u32);
s32 func_8005C018(s32, s32, u8 *);
extern s32 D_800CFB90[];
extern u16 D_800CFBAE[];

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern SVECTOR D_80010F14;

void func_8003F444(u8 *arg0) {
    u16 cdir_y;
    s16 timer0_old;
    u8 dummy_tbl[2] = { 0, 3 };
    SVECTOR dummy_sv;
    s32 temp_v1_5;

    dummy_sv = D_80010F14;
    (void) dummy_tbl;
    (void) dummy_sv;

    switch (*(u8 *) ((s8 *) arg0 + 6)) {
    case 0:
        *(s32 *) ((s8 *) arg0 + 0x14C) = 0x70000;
        *(u8 *) ((s8 *) arg0 + 6) = 1;
        D_800CFB90[0] |= 0x40;
        *(u8 *) ((s8 *) arg0 + 0x1D3) = (u8) (*(u8 *) ((s8 *) arg0 + 0x1D3) | 0x80);
    case 1:
        cdir_y = *(u16 *) ((s8 *) arg0 + 0x76);
        if (cdir_y & 0x200) {
            *(u16 *) ((s8 *) arg0 + 0x76) = cdir_y + ((cdir_y >> 2) & 0xFF);
        } else {
            *(u16 *) ((s8 *) arg0 + 0x76) = cdir_y - ((cdir_y >> 2) & 0xFF);
        }
        if ((*(u16 *) ((s8 *) arg0 + 0x76) & 0x3E0) == 0) {
            *(u16 *) ((s8 *) arg0 + 0x76) = *(u16 *) ((s8 *) arg0 + 0x76) & 0xFF00;
            *(u8 *) ((s8 *) arg0 + 6) = 2;
            *(u16 *) ((s8 *) arg0 + 0x158) = 0x2D;
        }
        func_8002959C(arg0, *(u32 *) ((s8 *) arg0 + 0x180), *(u32 *) ((s8 *) arg0 + 0x184), 0x200);
        break;
    case 2:
        func_80015E7C(arg0, *(u8 **) ((s8 *) arg0 + 0x180), *(u8 **) ((s8 *) arg0 + 0x184), 0);
        func_8002959C(arg0, *(u32 *) ((s8 *) arg0 + 0x180), *(u32 *) ((s8 *) arg0 + 0x184), 0x200);
        timer0_old = *(u16 *) ((s8 *) arg0 + 0x158);
        *(u16 *) ((s8 *) arg0 + 0x158) = timer0_old - 1;
        if (timer0_old == 0) {
            *(s32 *) ((s8 *) arg0 + 4) = 1;
        }
        func_800152C8(arg0, 0);
        break;
    }
    temp_v1_5 = **(s32 **) ((s8 *) arg0 + 0x178);
    if (temp_v1_5 & 0x4000) {
        func_8005C018(0, (((u32) (temp_v1_5 & 0x2000) >> 0xD) * 3) + 4, arg0);
        D_800CFBAE[0] |= 2;
    }
}
