/* identical to func_800619E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015930(void *arg0, void *arg1);
s32 func_80015558(void *arg0, s16 arg1, s16 arg2, s32 arg3);
s32 func_8001569C(void *arg0, s16 arg1, s32 arg2);
s32 func_80015FE8();
s32 func_8003795C(void *arg0);
extern u8 D_800CFBB5[];

typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x6E];
    u16 m76;
    char pad78[0x98];
    s32 m110;
    char pad114[0xB0];
    s16 m1C4;
    s16 m1C6;
    char pad1C8[0x54];
    u16 m21C;
    u16 m21E;
    s16 m220;
    char pad222[0x2];
    u16 m224;
} Rec_func_800619E4_arg0;

void func_800619BC(Rec_func_800619E4_arg0 *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;
    u8 *temp_a1;

    if (arg0->m110 & 1) {
        if (!(arg0->m21C & 0x1000)) {
            temp_v0 = arg0->m224 + 1;
            arg0->m224 = temp_v0;
            if ((s16)temp_v0 >= 0x3D) {
                arg0->m21C = arg0->m21C | 0x1000;
                temp_s0 = func_80015FE8();
                temp_s0_2 = (((temp_s0 >> (func_80015FE8() & 3)) & 1) << 8) - 0x880;
                arg0->m224 = 0x1E;
                arg0->m220 = (s16)(arg0->m76 - temp_s0_2);
                return;
            }
        }
    }
    if (!(arg0->m110 & 1)) {
        if (!(arg0->m21C & 0x1000)) {
            arg0->m224 = 0;
        }
    }
    if (arg0->m21C & 0x1000) {
        if ((s16)arg0->m224 != 0) {
            func_8001569C(arg0, arg0->m220, 0x28);
            temp_v0_2 = arg0->m224 - 1;
            arg0->m224 = temp_v0_2;
            if ((temp_v0_2 << 0x10) == 0) {
                arg0->m21C = arg0->m21C & 0xEFFF;
            }
            return;
        }
    }
    temp_v1 = arg0->m21E;
    if (temp_v1 < 0x12C) {
        arg0->m4 = 0xB01;
        return;
    }
    if (temp_v1 >= 0x1389) {
        arg0->m4 = 0x201;
        return;
    }
    if (temp_v1 < 0x7D0) {
        u8 *temp_a1;
        temp_a1 = &D_800CFBB5;
        if ((*temp_a1 == 2) && (func_80015930(arg0, temp_a1 - 5) == 0)) {
            arg0->m4 = 0x301;
            return;
        }
    }
    func_80015558(arg0, arg0->m1C4, arg0->m1C6, 0x28);
    func_8003795C(arg0);
}
