/* identical to func_80066778 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct Work {
    s16 v[4];
    u8 a;
    u8 b;
    u8 pad[6];
} Work;

#define F8(e, o)  (*(u8 *)((u8 *)(e) + (o)))
#define FS8(e, o) (*(s8 *)((u8 *)(e) + (o)))
#define F16(e, o) (*(u16 *)((u8 *)(e) + (o)))
#define F32(e, o) (*(s32 *)((u8 *)(e) + (o)))

s32 func_80015FE8(void);
void func_80015CB8(u8 *, u32, u32, u32);
s32 func_8001BF10(s32, s32, s16 *, s16 *);
u32 func_8002959C(u8 *, u32, u32, u32);

void func_80066750(u8 *arg0) {
    Work w;
    s32 t;
    s32 x;
    s32 f;

    do {
        w.a = 0xF;
        w.b = 0x11;
    } while (0);
    t = F8(arg0, 6);
    if (t == 1) goto body;
    if (t < 2 && t == 0) {
        F32(arg0, 0x14C) = 0xF000D;
        F8(arg0, 6) = 1;
        F16(arg0, 0x158) = 0x800;
        FS8(arg0, 0x16A) = 6;
        FS8(arg0, 0x16B) = 6;
        F8(arg0, 0x1C0) |= 1;
    } else {
        return;
    }
body:
    if (FS8(arg0, 0x16A) != 0) {
        FS8(arg0, 0x16A)--;
        F32(arg0, 0x3C) += 0x32;
    }
    if (FS8(arg0, 0x16A) == 0) {
        if (FS8(arg0, 0x16B) != 0) {
            FS8(arg0, 0x16B)--;
            F32(arg0, 0x3C) -= 0x32;
        }
    }
    F16(arg0, 0x76) += F16(arg0, 0x158);
    func_80015CB8(arg0, F32(arg0, 0x188), F32(arg0, 0x18C), 0);
    F16(arg0, 0x76) -= F16(arg0, 0x158);
    F8(arg0, 6) += func_8002959C(arg0, F32(arg0, 0x188), F32(arg0, 0x18C), 0x100);
    f = F8(arg0, 0x14D);
    if ((u32)(f - 0x29) < 0x3A && (f & 1) == 0) {
        u8 *p1;
        p1 = *(u8 **)(arg0 + 0x198);
        w.v[0] = 0;
        w.v[1] = 0;
        w.v[2] = 0;
        x = func_80015FE8() * 8 + 0x400;
        func_8001BF10(x, func_80015FE8() * 0x10, (s16 *)(p1 + 0x5A8), w.v);
    }
    if ((u32)(F8(arg0, 0x14D) - 0x64) < 5) {
        u8 *p2;
        u8 *p3;
        u8 *p4;
        u8 *p5;
        p2 = *(u8 **)(arg0 + 0x198);
        w.v[0] = 0;
        w.v[1] = 0;
        w.v[2] = 0;
        func_8001BF10(0x1000, func_80015FE8() * 0x10, (s16 *)(p2 + 0x5A8), w.v);
        p3 = *(u8 **)(arg0 + 0x198);
        w.v[0] = 0;
        w.v[1] = 0;
        w.v[2] = 0;
        func_8001BF10(0x1400, func_80015FE8() * 0x10, (s16 *)(p3 + 0x5A8), w.v);
        p4 = *(u8 **)(arg0 + 0x198);
        F32(p4, 0x5F8) = 0x40;
        F32(p4, 0x5FC) = 0x202030;
        F32(p4, 0x560) |= 0x80;
        p5 = *(u8 **)(arg0 + 0x198);
        F32(p5, 0x98) = 0x80;
        F32(p5, 0x9C) = 0x101030;
        F32(p5, 0) |= 0x80;
    }
}
