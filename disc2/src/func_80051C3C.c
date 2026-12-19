/* identical to func_80051C64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void func_8005BA00(s32 arg0, void *arg1);
extern u16 D_800C3B54;
extern s16 D_800C3B58;
extern void *D_800C3B5C;
extern u8 D_800CC1A0[];
extern s32 D_800CFB90;
extern s32 D_800CFB94;
extern u8 D_800D41F3;
extern u8 D_800D4202;
extern s8 D_800D5BB8;
extern s8 D_800DF300;
extern s32 D_800DF344;

typedef struct {
    char pad0[0x78];
    u16 m78;
} Unk80051C64;

void func_80051C3C(void) {
    u16 temp_a0;
    u16 temp_v0;
    u16 temp_v0_2;
    Unk80051C64 *ptr;
    Unk80051C64 *__repair_phase_ptr;
    u8 *base;

    base = D_800CC1A0;
    switch (D_800D4202) {
    case 0:
        D_800C3B54 = 1;
        D_800C3B58 = 3;
        D_800DF344 = D_800CFB94;
        D_800CFB94 |= 0x7F000000;
        func_8005BA00(0x02150000, 0);
        D_800D4202 = 1;
        D_800C3B5C = (D_800D41F3 * 0x1F8) + 0x413C + base;
        /* fallthrough */
    case 1:
        ptr = (Unk80051C64 *)D_800C3B5C;
        ptr->m78 = ptr->m78 - D_800C3B54;
        D_800C3B54 += *(u16 *)&D_800C3B58;
        if ((s16)ptr->m78 < -0x18F) {
            s32 tmp;

            base[0x8062] = 2;
            tmp = D_800C3B58;
            D_800C3B58 = -tmp;
        }
        break;

    case 2:
        __repair_phase_ptr = (Unk80051C64 *)D_800C3B5C;
        temp_a0 = D_800C3B54;
        temp_v0 = temp_a0 + *(u16 *)&D_800C3B58;
        D_800C3B54 = temp_v0;
        __repair_phase_ptr->m78 = __repair_phase_ptr->m78 - temp_a0;
        if ((temp_v0 << 16) <= 0) {
            D_800D5BB8 = 1;
            D_800DF300 = 1;
            D_800C3B54 = 0;
            D_800D4202 = 3;
            D_800CFB90 |= 0x8000;
            /* fallthrough */
        } else {
            break;
        }
    case 3:
        temp_v0_2 = D_800C3B54 + 1;
        D_800C3B54 = temp_v0_2;
        if ((s16)temp_v0_2 >= 5) {
            ((Unk80051C64 *)D_800C3B5C)->m78 = 0;
            base[0x8062] = 0;
            *(s32 *)(base + 0x82B4) = 0;
        }
        break;
    }
}
