/* identical to func_8003EC70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
typedef union {
    s32 w;
    u8 b[4];
} U14C;

typedef struct Work2 {
    /*0x00*/ s32 flags;
    /*0x04*/ u8 unk04;
    /*0x05*/ s8  unk05;
    /*0x06*/ u8  unk06;
    /*0x07*/ u8  state;
    /*0x08*/ u8  unk08;
    /*0x09*/ u8  unk09;
    /*0x0A*/ u8  pad0A[0x2E];
    /*0x38*/ s32 x;
    /*0x3C*/ s32 y;
    /*0x40*/ s32 z;
    /*0x44*/ u8  pad44[0x56];
    /*0x9A*/ u16 unk9A;
    /*0x9C*/ u8  pad9C[0x6A];
    /*0x106*/ u8 unk106;
    /*0x107*/ u8 pad107[5];
    /*0x10C*/ s16 unk10C;
    /*0x10E*/ u8  pad10E[0xA];
    /*0x118*/ s16 unk118;
    /*0x11A*/ s16 unk11A;
    /*0x11C*/ u8  pad11C[0x28];
    /*0x144*/ s16 unk144;
    /*0x146*/ u8  pad146[2];
    /*0x148*/ s16 unk148;
    /*0x14A*/ u8  pad14A[2];
    /*0x14C*/ U14C unk14C;
    /*0x150*/ u8  pad150[8];
    /*0x158*/ u16 unk158;
    /*0x15A*/ u8  pad15A[0x11];
    /*0x16B*/ s8  unk16B;
    /*0x16C*/ u8  pad16C[0x24];
    /*0x190*/ s32 unk190;
    /*0x194*/ s32 unk194;
    /*0x198*/ u8  pad198[0x2A];
    /*0x1C2*/ s16 unk1C2;
    /*0x1C4*/ u8  pad1C4[0xF];
    /*0x1D3*/ u8  unk1D3;
    /*0x1D4*/ u8  pad1D4[0x10];
    /*0x1E4*/ void *unk1E4;
} Work2;

typedef struct Om {
    /*0x00*/ s32 flags;
    /*0x04*/ u8  pad04[0x84];
    /*0x88*/ s32 unk88;
    /*0x8C*/ u8  pad8C[0x12];
    /*0x9E*/ u16 unk9E;
    /*0xA0*/ u8  padA0[0x1F8 - 0xA0];
} Om;

typedef struct OmSub {
    /*0x00*/ s32 unk00;
    /*0x04*/ u8  pad04[0x12];
    /*0x16*/ u16 unk16;
    /*0x18*/ u8 pad18[0x1F8 - 0x18];
} OmSub;

extern u8 D_800CFB90[];
extern u8  D_800CFBB0;
extern u8  D_800D02DC[];
extern void * D_800D41DC[3];

void func_800152C8(void *arg0, s32 arg1);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_80036E4C(Om *pOm);
s32 func_8003896C(s32 *arg0, Om *arg1, u32 arg2, s32 arg3);
s32 func_8004FB78(s32 *arg0, u32 arg1, s32 arg2, s32 arg3);
void func_80038834(void *arg0, void *arg1, u32 arg2, u32 arg3);
void func_80039498(s32 arg0, s32 arg1);
void func_80039530(s32 arg0, s32 arg1, s32 arg2);
void func_80042A84(Work2 *arg0);
void func_8005C018();

void func_8003EC8C(Work2 *p) {
    OmSub *ps;
    Om *pe;

    switch (p->state) {
    case 0:
        p->state = 1;
        p->unk14C.w = 0x70007;
        p->flags |= 4;
    case 1:
        p->state += func_8002959C((u8 *)p, p->unk190, p->unk194, 0x200);
        if (p->unk08 != 0xF) {
            if (p->unk14C.b[1] != 0x0E) return;
        } else {
            if (p->unk14C.b[1] != 0x1A) return;
        }
        p->state = 2;
        return;
    case 2:
        p->state = 3;
        p->unk14C.w = 8;
        p->unk144 = 1000;
        *(volatile u16 *)&p->unk158 = 0;
        p->unk158 = 5;
        p->unk1D3 |= 0x80;
        p->y += 0x226;
        if (p->unk08 == 0xF) {
            p->unk144 = 0x258;
            p->unk158 = 3;
            p->y -= 0x190;
        }
        p->unk148 = 0;
        func_800152C8(p, 0);
        p->unk106--;
        p->unk16B = 0;
        p->unk118 = p->x;
        p->unk11A = p->z;
    case 3:
        {
            s16 t = p->unk158;
            p->unk158 = t + 1;
            p->y += t * 30;
        }
        p->unk1C2 = func_8004FB78(&p->x, p->unk9A, 0x8000, 0);
        p->unk106 = p->y / -1800;
        for (pe = (Om *)D_800D02DC;
             pe < (Om *)D_800D41DC[0]; pe++) {
            ps = (OmSub *)((u8 *)pe + 0x88);
            if (pe->flags & 1) {
                if (!(pe->flags & 2)) {
                    func_80036E4C(pe);
                    if (func_8003896C(&p->x, pe, p->unk9A, 0)) {
                        if (p->unk1C2 == ps->unk00 - ps->unk16) {
                            p->unk1E4 = pe;
                            break;
                        }
                    }
                }
            }
        }
        if (p->unk1E4) {
            func_80038834(&D_800CFBB0, p->unk1E4, p->unk09 << 8, 0x30);
        }
        func_8002959C((u8 *)p, p->unk190, p->unk194, 0x200);
        if (p->unk10C < p->unk1C2 && p->unk16B == 0) {
            p->unk16B = -0x7B;
        }
        if (p->unk16B & 0x7F) {
            p->unk16B--;
            func_80042A84(p);
        }
        if (p->unk1C2 - 0x12C < p->y) {
            p->state = 4;
            func_80039498(1, 0);
            func_80039530(6, 0x96, 0);
        }
        break;
    case 4:
        p->state = 5;
        p->unk14C.b[0] = 9;
        if ((p->unk06 & 0xC) >= 5) p->unk14C.b[0] = 7;
        p->unk14C.b[1] = 4;
        p->unk14C.b[2] = 7;
        p->y = p->unk1C2;
        p->unk1D3 &= 0x7F;
        p->flags &= ~4;
        func_8005C018(1, 4, p);
        D_800CFBAE[0] |= 4;
    case 5:
        if (p->unk14C.b[1] == 6) {
            func_8005C018(1, 7, p);
        }
        p->unk106 = p->y / -1800;
        if (p->unk1E4) {
            func_80038834(&D_800CFBB0, p->unk1E4, p->unk09 << 8, 0x30);
        }
        p->state += func_8002959C((u8 *)p, p->unk190, p->unk194, 0x200);
        break;
    case 6:
        {
            s32 *q = D_800CFB90;
            *q &= ~0x40;
            if (p->unk1E4) {
                func_80038834((void *)(q + 8), p->unk1E4, p->unk09 << 8, 0x3E8);
            }
        }
        p->unk05 = 0;
        p->unk06 = 0;
        p->state = 0;
        break;
    }
}
