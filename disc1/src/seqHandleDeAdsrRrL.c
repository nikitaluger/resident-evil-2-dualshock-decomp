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
    u8 pad[8];
    s16 f2;
    u8 pad2[4];
    s16 fA;
    u8 pad3[2];
} S2;

void svmGetToneAtr(s16 a0, s16 a1, s16 a2, S784 *s);
void func_8007B78C(u16 a0, u16 a1, S2 *out);
void func_8007B7E8(S2 *in, s16 *o1, s16 *o2);
void setVagAtr(s16 a0, s16 a1, s16 a2, S784 *s);

void seqHandleDeAdsrRrL(s16 arg0, s16 arg1, s16 arg2, S784 s) {
    S2 local;
    s32 tmp;

    tmp = s.f24;
    svmGetToneAtr(arg0, arg1, arg2, &s);
    func_8007B78C(s.f10, s.f12, &local);
    local.fA = 0;
    local.f2 = tmp;
    func_8007B7E8(&local, &s.f10, &s.f12);
    setVagAtr(arg0, arg1, arg2, &s);
}
