/* identical to func_8007274C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct P8007274C {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0xD];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[1];
    u8 f15;
    u8 pad16[0x12];
    u8 f28;
    u8 f29;
    u8 pad2A[0x32];
    u16 f5C;
} P8007274C;

typedef struct T800AA144 {
    u16 f0;
    u16 f2;
} T800AA144;

extern P8007274C D_800D5BA8;
extern u8 D_800CC1A0;
extern u8 D_800D5BAA;
extern s32 D_800CFB2C;
extern u16 D_800CFBA8;
extern u8 D_800E86F4;
extern u8 *D_800CE590;
extern u8 D_800D47D4[];
extern u8 D_800D4B20[];
extern T800AA144 D_800AA100[];
extern u8 D_800A9C98[];
extern u8 D_800A9CA3[];
extern u8 D_800D0300[];

s32 func_80032154(s32 arg0);
void func_800772C4(s32 arg0, u32 arg1);
void func_8007246C(void);
void func_8002FE54(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void func_8005BA00(u32 arg0, u32 arg1);
void func_80031F88(u32 arg0, void *arg1);
void func_800769F8(void *arg0);
void func_8001CEFC(u32 arg0, u32 arg1, void *arg2);
void func_8006D3FC(void);

void func_80072704(void) {
    P8007274C *p;
    u8 *q;
    u8 *s1p;
    u8 *v1p;
    u8 *a0p;
    u32 a0val;
    u8 t;
    u32 a0v;
    u8 idx;
    u8 v7;
    u8 tblv;
    u32 f5cv;
    u32 st408;

    q = &D_800CC1A0;
    p = &D_800D5BA8;
    switch (D_800D5BAA) {
    case 0:
        a0val = D_800AA100[D_800D4B20[p->f11 * 8 + p->f12]].f0;
        if (p->f29 != 0) {
            if (p->f28 < 0xA) {
                p->f29 = 0;
            }
            p->f28 = p->f28 - 2;
        } else {
            if (p->f28 >= 0x51) {
                p->f29 = 1;
            }
            p->f28 = p->f28 + 2;
        }
        if ((*(u32 *)(q + 0x2128) & 0x2000) != 0) {
            p->f02 = 6;
            func_8002FE54(0xAF0010, 0xE400, 10, 0);
            func_8005BA00(0x4050000, 0);
            goto end724;
        }
        if (D_800CFB2C >= 0) {
            goto end724;
        }
        if ((*(u16 *)(q + 0x211C) & 0xA000) == 0) {
            goto end724;
        }
        if ((*(u16 *)(q + 0x211C) & 0x2000) != 0) {
            if (p->f13 < a0val) {
                p->f13 = p->f13 + 1;
                p->f02 = 2;
                goto shared408;
            }
            p->f02 = 1;
            func_8005BA00(0x4040000, 0);
        }
        if ((*(u16 *)(q + 0x211C) & 0x8000) != 0) {
            if (p->f13 != 0) {
                p->f13 = p->f13 - 1;
                p->f02 = 4;
            } else {
                goto end724;
            }
        } else {
            goto end724;
        }
    shared408:
        func_8005BA00(0x4080000, 0);
        p->f15 = 1;
        func_80031F88(2, (void *)func_8006D3FC);
        goto end724;
    case 1:
        if (D_800CFB2C < 0) {
            if ((*(u16 *)(q + 0x211C) & 0x8000) != 0) {
                p->f02 = 0;
                p->f29 = 0;
                p->f28 = 2;
            }
        }
        if ((*(u32 *)(q + 0x2128) & 0x3000) != 0) {
            p->f02 = 6;
            func_8002FE54(0xAF0010, 0xE400, 10, 0);
            func_8005BA00(0x4060000, 0);
        }
        goto end724;
    case 2:
    case 3:
        t = p->f03;
        a0v = t + 1;
        p->f03 = a0v;
        if (t < 0xB) {
            goto less2;
        }
        if (p->f02 != 2) {
            goto reset0;
        }
        if (func_80032154(2) != 0) {
            goto fail;
        }
        D_800CFBA8 = 0xA17;
        func_800769F8((void *)0x801A0000);
        p->f5C = 0x138;
        p->f02 = 3;
        goto reset;
    less2:
        if (p->f02 == 2) {
            tblv = D_800A9C98[a0v & 0xFF];
        } else {
            tblv = *(u8 *)((u8 *)D_800A9CA3 - (a0v & 0xFF));
        }
        p->f5C = p->f5C - tblv;
        goto end724;
    case 4:
    case 5:
        t = p->f03;
        a0v = t + 1;
        p->f03 = a0v;
        if (t < 0xB) {
            goto less4;
        }
        if (p->f02 != 4) {
            goto reset0;
        }
        if (func_80032154(2) == 0) {
            goto success4;
        }
    fail:
        p->f03 = 0xE;
        goto end724;
    success4:
        D_800CFBA8 = 0xA17;
        func_800769F8((void *)0x801A0000);
        *(s16 *)&p->f5C = -0x106;
        p->f02 = 5;
        goto reset;
    reset0:
        p->f02 = 0;
    reset:
        p->f03 = 0;
        p->f29 = 0;
        p->f28 = 2;
        goto end724;
    less4:
        if (p->f02 == 4) {
            p->f5C = p->f5C + D_800A9C98[a0v & 0xFF];
        } else {
            p->f5C = p->f5C + *(u8 *)((u8 *)D_800A9CA3 - (a0v & 0xFF));
        }
    end724:
        func_8007246C();
        return;
    case 6:
        if ((D_800E86F4 & 0x80) != 0) {
            return;
        }
        v1p = D_800CE590;
        v1p[0] = 0;
        s1p = v1p + ((v1p[1] & 0x80) != 0 ? 0x14 : 0xC);
        a0p = D_800D47D4;
        *(u16 *)(q + 0x860A) = *(u16 *)s1p;
        if (*(s16 *)a0p >= 4) {
            func_800772C4((s32)(a0p + 0xC0), *(u16 *)(s1p + 4));
        } else {
            func_800772C4((s32)(a0p + 0xA0), *(u16 *)(s1p + 4));
        }
        idx = s1p[6];
        if (idx != 0xFF) {
            a0p = q + (idx * 504) + 0x413C;
            *(s32 *)a0p = 0;
        }
        v7 = s1p[7];
        if ((v7 & 0x80) != 0) {
            func_8001CEFC(5, ((v7 & 0x60) >> 2) | 7, D_800D0300 + idx * 504);
        }
        func_8005BA00(0x4050000, 0);
        p->f01 = 0;
        return;
    default:
        return;
    }
}
