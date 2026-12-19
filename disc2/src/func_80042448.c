/* identical to func_80042470 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

s32 func_8002CEB0();
s32 func_8008DB5C();
s32 func_8008E1AC();
extern u8 D_800A6E33[];
extern u8 D_800A6E4C[];
extern s8 D_800A6E4D[];
extern u8 D_800A6E4E[];
extern u8 D_800A6E4F[];
extern u8 D_800A6E50[];

void func_80042448(void *arg0) {
    struct {
        u8 sp10[0x20];
        s16 sp30;
        s16 sp32;
        s16 sp34;
        s16 pad34;
        u16 sp38;
        u16 sp3A;
        u16 sp3C;
        u16 sp3E;
    } L;
    s32 v;
    s32 s0;
    s32 s2;
    void *p;
    s16 *q;
    s16 *s1;
    u8 kind;

    v = M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF;
    if (v != 0) {
        v = D_800A6E33[v];
        if (v != 0) {
            v = v - 1;
            kind = M2C_FIELD(arg0, u8 *, 8);
            p = M2C_FIELD(arg0, s32 *, 0x198) + D_800A6E4C[v * 6] * 0xAC;
            if ((kind & 1) && (kind < 0xA)) {
                p += 0x2B0;
            }
            kind = M2C_FIELD(arg0, u8 *, 8);
            if ((kind == 0xE) || (kind == 0x41)) {
                p += 0xAC;
                q = p + 0x68;
            } else {
                q = p + 0x68;
            }
            s0 = (v << 1) + v;
            s0 = s0 << 1;
            s2 = M2C_FIELD(arg0, s32 *, 0x198);
            M2C_FIELD(p, s32 *, 0) |= 0x41;
            s1 = p + 0x18;
            M2C_FIELD(p, s16 *, 0x84) = D_800A6E4D[s0];
            M2C_FIELD(p, s8 *, 0x79) = 1;
            M2C_FIELD(p, s8 *, 0x7A) = 0;
            M2C_FIELD(p, s16 *, 0x86) = D_800A6E4F[s0];
            M2C_FIELD(p, s16 *, 0x68) = 0;
            M2C_FIELD(p, s16 *, 0x6A) = 0;
            M2C_FIELD(p, s16 *, 0x6C) = 0;
            func_8008E1AC(q, s1);
            func_8002CEB0(s2 + 0x7AC, s1, p + 0x48);
            M2C_FIELD(p, u16 *, 0x38) = M2C_FIELD(arg0, u16 *, 0x1C2);
            L.sp30 = 0;
            L.sp32 = *(u16 *)(D_800A6E50 + s0) + M2C_FIELD(arg0, u16 *, 0x76);
            L.sp34 = 0;
            func_8008E1AC(&L.sp30, L.sp10);
            L.sp30 = D_800A6E4E[s0];
            L.sp32 = 0;
            func_8008DB5C(L.sp10, &L.sp30, &L.sp38);
            M2C_FIELD(p, u16 *, 0x3A) = L.sp38;
            M2C_FIELD(p, u16 *, 0x3C) = L.sp3C;
        }
    }
}
