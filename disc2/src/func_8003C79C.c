/* identical to func_8003C780 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8002959C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 D_800CFB90[];

typedef struct {
    u16 v[3];
} Tbl;
extern Tbl D_80010ECC;

typedef struct {
    u8 pad0[0x6];
    u8 state;
    u8 pad7;
    u8 f8;
    u8 pad9[0x105];
    u16 f10E;
    u8 pad110[0x3C];
    s32 f14C;
    u8 pad150;
    s8 f151;
    u8 pad152[0x6];
    u16 f158;
    u8 pad15A[0x26];
    s32 f180;
    s32 f184;
} S;

void func_8003C79C(S *arg0) {
    Tbl tbl;
    tbl = D_80010ECC;
    switch (arg0->state) {
    case 0:
        arg0->f14C = tbl.v[arg0->f151] + 0x70000;
        arg0->state = 1;
        D_800CFB90[0] &= ~0x80;
        D_800CFB90[0] &= ~0x40;
        arg0->f158 = 0;
    case 1:
        func_8002959C(arg0, arg0->f180, arg0->f184, 0x200);
        if ((s16)(++arg0->f158) >= 0x12D && arg0->f8 == 0xB) {
            u32 x;
            x = arg0->f10E & 0xFFF;
            if (x == 0x13 || x < 2 || x == 8) {
                arg0->f14C = 0x70011;
                arg0->state = 2;
            }
        }
        break;
    case 2:
        if (func_8002959C(arg0, arg0->f180, arg0->f184, 0x200) != 0) {
            arg0->f14C = 0x70012;
            arg0->state = 3;
        }
        break;
    case 3:
        func_8002959C(arg0, arg0->f180, arg0->f184, 0x200);
        break;
    }
}
