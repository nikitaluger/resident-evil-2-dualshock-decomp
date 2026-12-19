/* identical to func_800645D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 v[3];
} Rec6;

extern Rec6 D_8001195C;
extern s32 D_800CFBE8;
extern s32 D_800CFBF0;

s32 func_80015614(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);

void func_800645B0(u8 *arg0, s32 arg1, s32 arg2) {
    Rec6 sp10;
    s16 dir;

    sp10 = D_8001195C;
    switch (arg0[6]) {
    case 0:
        *(s32 *)(arg0 + 0x14C) = sp10.v[*(s8 *)(arg0 + 0x151)] + 0x70000;
        arg0[6] = 1;
        arg0[0x1C0] &= 0xED;
        if ((*(u16 *)(arg0 + 0x21C) & 0x2000) != 0) {
            *(s32 *)(arg0 + 0x14C) = 0x70006;
            arg0[6] = 4;
            *(s32 *)(arg0 + 0x144) = 0;
            arg0[0x1C0] |= 0x12;
            if (*(s16 *)(arg0 + 0x10C) != 0 &&
                *(s16 *)(arg0 + 0x10C) < *(s16 *)(arg0 + 0x1C2) - 500) {
                *(s32 *)(arg0 + 0x14C) = sp10.v[*(s8 *)(arg0 + 0x151)] + 0x70000;
                arg0[6] = 1;
            }
            break;
        }
    case 1:
        func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
        break;
    case 2:
        dir = func_80015614(arg0, D_800CFBE8, D_800CFBF0, 1);
        *(s32 *)(arg0 + 0x14C) = 0x70009;
        if (dir < 0) {
            *(s32 *)(arg0 + 0x14C) = 0x7000B;
        }
        arg0[6] = 3;
        *(s8 *)(arg0 + 0x16B) = 0;
    case 3:
        if (func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200) != 0 &&
            *(s8 *)(arg0 + 0x16B) == 0) {
            *(s8 *)(arg0 + 0x16B) = 1;
            arg0[0x14C]++;
        }
        break;
    case 4:
        arg0[6] += func_8002959C(arg0, arg1, arg2, 0x200);
        break;
    case 5:
        arg0[0x1C0] &= 0xED;
        if (*(u16 *)(arg0 + 0x21E) >= 0x1771) {
            arg0[0x1C0] |= 0x12;
        }
        *(s32 *)(arg0 + 0x14C) = 0x70006;
        break;
    case 6:
        arg0[6] += func_8002959C(arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        arg0[6] = 0;
        *(u16 *)(arg0 + 0x21C) &= 0xDFFF;
        break;
    }
}
