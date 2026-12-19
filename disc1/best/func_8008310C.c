extern u8 *D_800EA250[];
extern u16 D_800DCC46;
extern u8 D_800DCC3A;
extern u8 D_800DCC3D;
extern u8 D_800DCC3E;
extern u8 D_800DCC3B;
extern u8 D_800DCC35;
extern u8 D_800DCC32;
extern u8 D_800DCC40;
extern u8 D_800DCC44;
extern s16 D_800D6C40;
extern u8 D_800D4C80[];
extern s16 D_800DCCB0[];
extern s16 D_800DCCB2[];
extern s16 D_800CBCD4[];
typedef struct { u8 f0; u8 pad[53]; } Row_D_800CBCED;
extern Row_D_800CBCED D_800CBCED[];
extern u16 D_800C440C;
extern u16 D_800C440E;
extern u16 D_800C4412;
extern u16 D_800C4414;
extern u16 D_800EAEA0;
extern u16 D_800EAEA2;

s32 func_800835E8(s32 arg0);
void func_80081A00(s32 arg0, s32 arg1);

void func_8008310C(s32 arg0) {
    u8 *entry;
    u32 tmp;
    u32 a1;
    u32 a3;
    u32 p1;
    u32 p2;
    u32 var_s1;
    u32 var_s2;
    u32 s0;
    s32 var_a1;
    s32 var_a3;
    s16 i;
    s32 v0;
    s32 v1;

    tmp = D_800DCC46;
    entry = D_800EA250[tmp & 0xFF] + ((tmp >> 8) * 0xB0);

    a1 = *(u16 *)(entry + 0x58) * 0x81;
    a3 = *(u16 *)(entry + 0x5A) * 0x81;

    p1 = (a1 * D_800DCC3A) / 127;
    p2 = (a3 * D_800DCC3A) / 127;

    a1 = (p1 * D_800DCC3D) / 127;
    a3 = (p2 * D_800DCC3D) / 127;

    if (D_800DCC3E < 0x40) {
        var_s2 = a1;
        var_s1 = ((a3 * D_800DCC3E) / 63);
    } else {
        v0 = 0x7F - D_800DCC3E;
        var_s1 = a3;
        var_s2 = ((a1 * v0) / 63);
    }

    if (D_800DCC3B < 0x40) {
        var_s1 = ((var_s1 * D_800DCC3B) / 63);
    } else {
        v0 = 0x7F - D_800DCC3B;
        var_s2 = ((var_s2 * v0) / 63);
    }

    if (D_800DCC35 < 0x40) {
        var_s1 = ((D_800DCC35 * var_s1) / 63);
    } else {
        v0 = 0x7F - D_800DCC35;
        var_s2 = ((var_s2 * v0) / 63);
    }

    if (D_800D6C40 == 1) {
        if (var_s2 < var_s1) {
            var_s2 = var_s1;
        } else {
            var_s1 = var_s2;
        }
    }

    func_800835E8((D_800DCC32 - D_800DCC40) & 0x3F);

    s0 = arg0 & 0xFF;
    D_800DCCB2[s0 * 8] = (s16)var_s1;
    D_800DCCB0[s0 * 8] = (s16)var_s2;
    D_800D4C80[s0] |= 3;

    if (s0 < 0x10) {
        var_a1 = 1 << s0;
        var_a3 = 0;
    } else {
        var_a1 = 0;
        var_a3 = 1 << (s0 - 0x10);
    }

    D_800CBCD4[(arg0 & 0xFF) * 0x1B] = 0xA;

    i = 0;
    if (D_800D7854 != 0) {
        do {
            D_800CBCED[i].f0 &= 1;
            i++;
        } while (i < D_800D7854);
    }

    D_800CBCED[arg0 & 0xFF].f0 = 2;

    D_800C440C |= var_a1;
    D_800C440E |= var_a3;
    D_800EAEA0 &= ~D_800C440C;
    D_800EAEA2 &= ~D_800C440E;

    if (D_800DCC44 & 4) {
        D_800C4412 |= var_a1;
        D_800C4414 |= var_a3;
    } else {
        D_800C4412 &= ~var_a1;
        D_800C4414 &= ~var_a3;
    }

    func_80081A00(1, ((var_a3 & 0xFF) << 16) | (s16)var_a1);
}
