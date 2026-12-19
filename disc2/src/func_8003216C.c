/* identical to func_80032150 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)

void func_800396B0(void);
extern u8 D_800A2128[];
extern s32 D_800CE2E4;
extern s32 D_800CFB2C[];
extern u16 D_800D41F0;
struct S8L { s8 x; };
extern struct S8L D_800D41F2;
extern u8 D_800D7590[];
extern s32 D_800D75F4;
extern u8 D_800D7628[];
extern void *D_800DF2F0;
extern s8 D_800DFD13;
extern u8 D_800E2A40[];
extern s32 D_800E8938;
extern s32 D_800EADEC;
extern u8 D_800EADF4;

void func_8003216C(s32 arg0, s32 arg1) {
    u8 *t1 = D_800D7628;
    u8 *t0 = D_800D7590;
    u8 *a3 = (u8 *)((arg0 << 5) + (s32)D_800A2128);
    u16 v;
    s16 a2;

    switch (M2C_FIELD(a3, u16 *, 0x14)) {
        case 0:
            arg1 = 0x80198000;
            break;
        case 1:
            arg1 = 0x8014FC20;
            break;
        case 2:
            arg1 = D_800CE2E4;
            break;
    }

    D_800D41F2.x = (s8)arg0;
    v = M2C_FIELD(a3, u16 *, 0xC);
    D_800EADEC = arg1 + 8;
    D_800E8938 = arg1 + 0x20;
    D_800D41F0 = v;
    v = M2C_FIELD(a3, u16 *, 0xA);
    D_800D75F4 = arg1;
    D_800DF2F0 = D_800E2A40;
    t1[0x10] = 0;
    t1[0x14] = 0;
    M2C_FIELD(t1, u16 *, 0x12) = v;
    a2 = 0x10;
    if (D_800D41F0 == 1) {
        a2 = 0x18;
    }
    M2C_FIELD(t0, s16 *, 0x52) = a2;
    M2C_FIELD(t0, s16 *, 4) = a2;
    M2C_FIELD(t0, s16 *, 0x4C) = (s16)M2C_FIELD(a3, s32 *, 0x10);
    M2C_FIELD(t0, u16 *, 0x50) = M2C_FIELD(a3, u16 *, 0x12);
    M2C_FIELD(t0, u16 *, 0x5A) = M2C_FIELD(a3, u16 *, 0x18);
    M2C_FIELD(t0, u16 *, 0x5C) = M2C_FIELD(a3, u16 *, 0xC);
    if (M2C_FIELD(t0, u16 *, 0x5A) & 2) {
        if (M2C_FIELD(t1, u8 *, 0x16) == 2) {
            t1[0x16] = 1;
            D_800DFD13 = 2;
            M2C_FIELD(t0, u16 *, 0x5A) = (M2C_FIELD(t0, u16 *, 0x5A) & 0xFF7F) | 0x40;
        } else {
            t1[0x16] = 0;
            D_800DFD13 = 0;
        }
    } else {
        t1[0x16] = 0;
    }
    M2C_FIELD(t1, s16 *, 0xE) = (s16)((M2C_FIELD(a3, u16 *, 0x1A) * D_800EADF4) / 100);
    M2C_FIELD(t1, s16 *, 0x18) = 0;
    t1[0x17] = 0;
    M2C_FIELD(t1, u16 *, 0x20) = M2C_FIELD(a3, u16 *, 8);
    D_800CFB2C[0] = (D_800CFB2C[0] | 0x200) & 0xFFFF7FFF;
    func_800396B0();
}
