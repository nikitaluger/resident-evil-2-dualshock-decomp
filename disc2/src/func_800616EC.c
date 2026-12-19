/* identical to func_80061714 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80015558(u8 *, s32, s32, s16);
s32 func_80015614(u8 *, s32, s32, s16);
void func_8001569C(u8 *, s16, s16);
s32 func_80015FE8(void);
void func_8003795C(u8 *);
s32 func_80015930(void *, void *);
extern u8 *D_800D7600;
extern u16 D_800DFA90;
extern u8 D_800A88C0[];
extern void (*D_800A8918[])(u8 *, u16);
extern u8 D_800CFBB0[];

typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x6E];
    u16 m76;
    char pad78[0x96];
    u16 m10E;
    s32 m110;
    char pad114[0x3D];
    s8 m151;
    char pad152[0x72];
    s16 m1C4;
    s16 m1C6;
    char pad1C8[0x28];
    u32 m1F0;
    char pad1F4[0x28];
    u16 m21C;
    u16 m21E;
    s16 m220;
    char pad222[0x2];
    u16 m224;
} A;

typedef struct {
    char pad0[0x8];
    u8 f8;
    char pad9[0x2F];
    s32 m38;
    char pad3C[0x4];
    s32 m40;
} B;

void func_800616EC(u8 *arg0) {
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;
    B *p;
    u32 dfa;

    p = (B *)D_800D7600;
    dfa = D_800DFA90;
    if (((A *)arg0)->m110 & 1) {
        if (!(((A *)arg0)->m21C & 0x1000)) {
            temp_v0 = ((A *)arg0)->m224 + 1;
            ((A *)arg0)->m224 = temp_v0;
            if ((s16)temp_v0 >= 0x3D) {
                ((A *)arg0)->m21C |= 0x1000;
                temp_s0 = func_80015FE8();
                temp_s0_2 = (((temp_s0 >> (func_80015FE8() & 3)) & 1) << 8) - 0x880;
                ((A *)arg0)->m224 = 0x1E;
                ((A *)arg0)->m220 = (s16)(((A *)arg0)->m76 - temp_s0_2);
                return;
            }
        }
        if (!(((A *)arg0)->m110 & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(((A *)arg0)->m21C & 0x1000)) {
        ((A *)arg0)->m224 = 0U;
block_7:
        if (((A *)arg0)->m21C & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16)((A *)arg0)->m224 != 0) {
        func_8001569C(arg0, ((A *)arg0)->m220, 0x28);
        temp_v0_2 = ((A *)arg0)->m224 - 1;
        ((A *)arg0)->m224 = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            ((A *)arg0)->m21C &= 0xEFFF;
        }
    } else {
block_11:
        if (p != NULL) {
            if (((A *)arg0)->m151 != 0) {
                D_800A8918[D_800A88C0[p->f8]](arg0, ((A *)arg0)->m10E);
            }
            if ((dfa < 0x7D0U) && (dfa < ((A *)arg0)->m1F0)) {
                D_800A8918[D_800A88C0[p->f8]](arg0, ((A *)arg0)->m10E);
            }
        }
        if ((u16)((A *)arg0)->m21E < 0x12CU) {
            ((A *)arg0)->m4 = 0xB01;
            return;
        }
        if ((u16)((A *)arg0)->m21E >= 0x1389U) {
            ((A *)arg0)->m4 = 0x201;
            return;
        }
        if ((u16)((A *)arg0)->m21E < 0x7D0U) {
            if (D_800CFBB0[5] == 2) {
                if (func_80015930(arg0, D_800CFBB0) == 0) {
                    ((A *)arg0)->m4 = 0x301;
                    return;
                }
            }
        }
        if ((dfa < 0x5DCU) && (func_80015614(arg0, p->m38, p->m40, 0x4B0) == 0) && (var_a3 = -0x28, (((A *)arg0)->m110 & 1) == 0)) {
            var_a1 = p->m38;
            var_a2 = p->m40;
        
        func_80015558(arg0, var_a1, var_a2, var_a3);} else {
            var_a1 = (s32)((A *)arg0)->m1C4;
            var_a2 = (s32)((A *)arg0)->m1C6;
            var_a3 = 0x28;
        
        func_80015558(arg0, var_a1, var_a2, var_a3);}
        func_8003795C(arg0);
    }
}
