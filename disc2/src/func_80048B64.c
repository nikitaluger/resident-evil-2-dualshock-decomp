/* identical to func_80048B8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
typedef struct {
    u8 pad000[6];
    u16 f006;               /* 0x06 */
    u8 pad008[0x30];        /* 0x08 */
    u8 buf38[0x3E];         /* 0x38 */
    u16 f076;               /* 0x76 */
    u8 pad078[0x94];        /* 0x78 */
    s16 f10C;               /* 0x10C */
    u16 f10E;               /* 0x10E */
    u8 pad110[0x34];        /* 0x110 */
    u16 f144;               /* 0x144 */
    u8 pad146[6];           /* 0x146 */
    s32 f14C;               /* 0x14C */
    u8 pad150[4];           /* 0x150 */
    u16 f154;               /* 0x154 */
    u8 pad156[0x6C];        /* 0x156 */
    s16 f1C2;               /* 0x1C2 */
} S480B8C;

extern u32 D_800A6F4C[];
extern u32 D_800A6F98[];
extern u8 D_800A6F48[];
extern u8 D_800A6E8E[];
extern u8 D_800A68A4[];
extern s32 D_800CE2C8;

void func_80041070(void *, void *);
void func_80042954(void *);
void func_800410A4(void *, s32, void *);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 func_8005BA00(u32 arg0, void *arg1);
void func_800395D4(int arg0, int arg1, int arg2, int arg3);
s32 func_80069F54(u32 arg0);
s32 func_8006A23C(void);
void func_80042A84(void *arg0);

void func_80048B64(S480B8C *arg0, u32 arg1, u32 arg2, s32 arg3) {
    u8 s4;

    s4 = 2;
    switch (((u8 *)arg0)[7]) {
    case 0:
        arg0->f14C = 0x7000A;
        arg0->f154 |= 0x4000;
        ((void (*)(void *))D_800A6F4C[arg0->f10E & 0xFFF])(arg0);
        {
            s32 off = (arg0->f10E & 0xFFF) * 24;
            u8 *p = &D_800A68A4[D_800A6F48[s4] * 8];
            func_80041070(arg0, (void *)(off + (s32)p));
        }
        ((u8 *)arg0)[7] = 1;
        func_8005BA00(0x10B0001, arg0->buf38);
        {
            s32 j = (arg0->f10E & 0xFFF) - 2;
            func_800395D4(0xF, 0, D_800A6E8E[j * 6], 0);
        }
        func_80042954(arg0);
        if (func_8002959C((u8 *)arg0, arg1, arg2, 0x200) != 0) {
            arg0->f14C = 0x7000B;
            ((u8 *)arg0)[7] = 2;
        }
        break;
    case 1:
        func_80042954(arg0);
        if (func_8002959C((u8 *)arg0, arg1, arg2, 0x200) != 0) {
            arg0->f14C = 0x7000B;
            ((u8 *)arg0)[7] = 2;
        }
        break;
    case 2:
        func_80042954(arg0);
        D_800CFBAE[0] |= 1;
        {
            s32 off = (arg0->f10E & 0xFFF) * 24;
            u8 *p = &D_800A68A4[D_800A6F48[s4] * 8];
            func_800410A4(arg0, (((arg0->f10E & 0xFFF) - 1) << 16) | s4,
                          (void *)(off + (s32)p));
        }
        func_8002959C((u8 *)arg0, arg1, arg2, 0x200);
        ((void (*)(void *))D_800A6F98[arg0->f10E & 0xFFF])(arg0);
        if ((arg3 & 0x100) == 0) {
            arg0->f006 = 3;
            func_8005BA00(0x10C0001, arg0->buf38);
            return;
        }
        if ((arg3 & 0x40) == 0) {
            ((u8 *)arg0)[7] = 3;
            return;
        }
        if (arg0->f10C != 0 && arg0->f10C < arg0->f1C2 && (((u8 *)&arg0->f14C)[1] & 3) == 0) {
            func_80042A84(arg0);
        }
        break;
    case 3:
        arg0->f14C = 0x7000D;
        ((u8 *)arg0)[7] = 4;
        arg0->f144 = 0;
        func_8005BA00(0x10C0001, arg0->buf38);
    case 4:
        ((u8 *)arg0)[7] += func_8002959C((u8 *)arg0, arg1, arg2, 0x200);
        if (arg3 & 0x40) {
            if (func_80069F54(arg0->f10E & 0xFFF) != 0) {
                arg0->f006 = 0x102;
                return;
            }
            if (D_800CE2C8 & 0x40) {
                if (func_8006A23C() != 0) {
                    arg0->f006 = 4;
                } else {
                    func_8005BA00(0x1010001, arg0->buf38);
                }
            }
        }
        break;
    case 5:
        arg0->f006 = 1;
        break;
    }
    if (arg3 & 8) {
        arg0->f076 -= 8;
    }
    if (arg3 & 2) {
        arg0->f076 += 8;
    }
}
