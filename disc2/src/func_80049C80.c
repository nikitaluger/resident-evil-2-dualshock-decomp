/* identical to func_80049CA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32 arg0, u32 arg1);
void func_8008FA9C(void *arg0);
s32 func_8008FCA0(void *arg0, void *arg1);
void func_8008DDBC(s32 arg0, s32 arg1);
void func_8008F8D0(s32 arg0, void *arg1);
void func_80091264(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern u8 *D_800CE2DC[];
extern s16 D_800D47D8[];
extern u32 D_800EA1F8[];
extern u8 *D_800EAA88[];

void func_80049C80(void) {
    s16 *base;
    u8 *p;
    u8 *var_s4;
    s32 n;
    s16 v;
    s32 temp_s6;
    s16 *temp_s5;
    u8 *var_s2;
    u32 *var_s7;
    u8 *temp_s0;
    u8 *temp_s1;

    func_8008DDBC(0xA0, 0x78);
    base = D_800D47D8;
    p = D_800CE2DC[0];
    var_s4 = D_800EAA88[0];
    n = *p;
    v = *base;
    var_s4 = var_s4 + (n * 4);
    { s32 __add_a = (v << 4); s32 __add_b = (s32)(base + 0x84); temp_s6 = __add_b + __add_a; }
    if (n != 0) {
        temp_s5 = (s16 *)((u8 *)base - 0x6240);
        var_s7 = D_800EA1F8;
        var_s2 = var_s4;
        var_s2 += 2;
        n -= 1;
        do {
            var_s4 -= 4;
            var_s2 -= 4;
            if ((*var_s4 & 1) && (func_80077318(temp_s6, *(u8 *)(var_s2 - 1)) != 0)) {
                temp_s0 = (u8 *)var_s7[((u8 *)temp_s5)[0]] + (n << 5);
                temp_s1 = temp_s0 + 0xC;
                func_8008FA9C(temp_s1);
                func_80091264(temp_s0, 1, 0, 0x95, 0);
                func_8008FCA0(temp_s0, temp_s1);
                func_8008F8D0(*(s32 *)((u8 *)temp_s5 - 0x3B4) + (*(u16 *)var_s2 * 4), temp_s0);
            }
            if (n == 0) {
                break;
            }
            n -= 1;
        } while (1);
    }
}
