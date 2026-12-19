/* identical to func_801926E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s8 unk0;
    s8 pad1;
    s8 unk2;
    u8 unk3;
    s8 unk4;
    s8 pad5;
    s8 unk6;
    u8 unk7;
    s8 unk8;
    s8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 padD;
    u8 unkE;
} D80197000_t;

extern D80197000_t D_80197018;
extern s32 D_800CE2B8;
extern u16 D_800CE2BC;
extern u16 D_800CE2BE;
extern s32 D_800CE2C8[];
extern s32 D_800CFB2C;
extern s32 D_80196FA8;
extern s32 D_80196FAC;

extern void func_80039498(s32, s32);
extern void func_80039530(s32, s32, s32);
extern void func_800395D4(s32, s32, s32, s32);
extern void func_8005BA00(s32, s32);
extern void func_80194258(s32, s32, s32, s32);
extern void func_80194580(u8);
extern void func_8019640C(void);

void func_801926F8(void) {
    D80197000_t *p = &D_80197018;
    s32 temp_a0;
    u8 temp_a0_2;
    u8 temp_v0;

    switch (p->unk3) {
    case 0:
        p->unkB = 0x80;
        p->unk9 = 2;
        p->unkA = 0;
        p->unkC = 0;
        p->unk8 = 0;
        D_80196FA8 = 0;
        p->unk3 = 1;
        D_80196FAC = (s32)p->unkE;
        /* fallthrough */
    case 1:
        temp_a0_2 = p->unkA + 1;
        p->unkA = temp_a0_2;
        p->unkB = (u8)(p->unkB - 0x10);
        p->unkC = (u8)(p->unkC + 0x10);
        if ((temp_a0_2 & 0xFF) == 8) {
            p->unkB = 0;
            p->unkC = 0x80;
            p->unk3 = (u8)(p->unk3 + 1);
        }
        break;
    case 2:
        if (D_800CFB2C < 0) {
            if ((D_800CE2BC & 0x4000) && (p->unk7 == 0)) {
                p->unk7 += 1;
                func_8005BA00(0x04040000, 0);
            }
            if (D_800CE2BC & 0x1000) {
                if (p->unk7 != 0) {
                    p->unk7 = (u8)(p->unk7 - 1);
                    func_8005BA00(0x04040000, 0);
                    goto block_17;
                }
                goto block_18;
            }
            goto block_17;
        }
block_17:
        if (p->unk7 == 0) {
block_18:
            if ((D_800CE2BE & 0x8000) && (p->unkE == 1)) {
                p->unkE = 0;
                func_8005BA00(0x04040000, 0);
            }
            if ((D_800CE2BE & 0x2000) && (p->unkE == 0)) {
                p->unkE = 1;
                func_8005BA00(0x04040000, 0);
            }
        }
        func_8019640C();
        if (D_800CE2C8[0] & 0x2000) {
            func_8005BA00(0x04050000, 0);
            p->unk3 = 3;
            p->unkE = (u8)D_80196FAC;
        }
        if ((D_800CE2C8[0] & 0x1000) || (D_800CE2B8 & 0x800)) {
            if (p->unk7 == 0) goto do_select;
            if (p->unk7 == 1) goto do_cancel;
            goto after_confirm;
        do_select:
            temp_a0 = D_800CFB2C | 0x20000;
            D_800CFB2C = temp_a0;
            if (p->unkE == 1) {
                D_800CFB2C = temp_a0 | 0x20;
            }
            p->unk6 = 1;
            p->unk2 = 3;
            func_80039498(7, 0);
            func_80039530(9, 0xFF, 0);
            func_800395D4(4, 0xFF, 0x3C, 0xA);
            goto after_confirm;
        do_cancel:
            func_8005BA00(0x04050000, 0);
            p->unk3 = 3;
            p->unkE = 0;
        after_confirm:;
        }
        break;
    case 3:
        p->unk8 = 0;
        temp_v0 = p->unkA - 1;
        D_80196FA8 = 1;
        p->unkA = temp_v0;
        p->unkB += 0x10;
        p->unkC -= 0x10;
        if (!(temp_v0 & 0xFF)) {
            p->unkB = 0x80;
            p->unkC = 0;
            p->unk7 = 1;
            p->unk2 = 0;
            p->unk3 = 0;
            p->unk4 = 0;
        }
        break;
    }

    func_80194580(p->unk7);
    func_80194258(1, 1, 0x14, D_80196FA8);
}
