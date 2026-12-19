/* identical to func_8007BAA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[0xA];
    u8 fA;
    u8 pad1[0x10 - 0xB];
    s16 f10;
    s16 f12;
    u8 pad2[0x24 - 0x14];
    u8 f24;
    u8 pad3[3];
} S784;

typedef struct {
    u8 pad[6];
    s16 f2;
    u8 pad2[4];
    s16 fA;
    u8 pad3[4];
} S2;

void func_8007FB44(s16 a0, s16 a1, s16 a2, S784 *s);
void func_8007B744(u16 a0, u16 a1, S2 *out);
void func_8007B7A0(S2 *in, s16 *o1, s16 *o2);
void func_80081320(s16 a0, s16 a1, s16 a2, S784 *s);

void func_8007BA58(s16 arg0, s16 arg1, s16 arg2, S784 s) {
    S2 local;
    s32 tmp;

    tmp = s.f24;
    func_8007FB44(arg0, arg1, arg2, &s);
    func_8007B744(s.f10, s.f12, &local);
    local.fA = 0;
    local.f2 = tmp;
    func_8007B7A0(&local, &s.f10, &s.f12);
    func_80081320(arg0, arg1, arg2, &s);
}
