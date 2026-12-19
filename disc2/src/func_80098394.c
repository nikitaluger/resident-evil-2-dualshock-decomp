/* identical to func_800983DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct PadObj {
    u8 pad0[0x14];
    s32 unk14;
    s32 (*unk18)(void *);
    u8 pad1C[0x14];
    u8 *unk30;
    u8 pad34[0x2];
    u8 unk36;
    u8 unk37;
    u8 pad38[0x4];
    u8 *unk3C;
    u8 pad40[0x4];
    u8 unk44;
    u8 pad45[1];
    u8 unk46;
    s8 unk47;
    u8 pad48[0x1];
    s8 unk49;
    u8 unk4A;
    u8 pad4B[0x5];
    u8 unk50;
    u8 pad51[0x97];
    u8 unkE8;
} PadObj;

s32 func_80096D8C(void *arg0);
s32 func_800986D4(void *arg0);
extern s32 (*D_800C395C)(void *);

void func_80098394(PadObj *arg0) {
    s32 (*temp_v0_2)(void *);
    s32 var_a0;
    s32 temp_v0;
    s32 temp_s1;
    s32 temp_v1;

    temp_s1 = arg0->unkE8;
    temp_v0 = arg0->unk3C[0] >> 4;
    arg0->unkE8 = temp_v0;
    if (temp_v0 == 0xF) {
        arg0->unkE8 = temp_s1;
    } else {
        arg0->unk30[0] = 0;
        arg0->unk30[1] = arg0->unk3C[0];
        for (var_a0 = 2; var_a0 < (s32)arg0->unk44; var_a0++) {
            arg0->unk30[var_a0] = arg0->unk3C[var_a0];
        }
    }
    if (((arg0->unk3C[1] == 0) && ((arg0->unk46 != 1) || (arg0->unk14 != 0)) && (arg0->unk50 == 0)) ||
        ((func_800986D4(arg0) == 0) && (arg0->unk37 == 0) && (arg0->unk4A == 0) && (arg0->unkE8 != temp_s1))) {
        D_800C395C(arg0);
    }
    arg0->unk4A = 0;
    if ((((u32)((arg0->unk46 - 2) & 0xFF)) < 0xFCU) && (arg0->unk3C[0] != 0xF3)) {
        D_800C395C(arg0);
    }
    temp_v1 = arg0->unk46;
    if ((temp_v1 == 0) || (temp_v1 == 0xFF) || (arg0->unk36 != 0)) {
        switch (temp_v1) {
        case 0xff:
            break;
        case 0:
            {
                if (arg0->unkE8 != 0) {
                    arg0->unk49 = 1;
                    arg0->unk46 = (u8)(arg0->unk46 + 1);
                }
            }
            break;
        case 1:
            {
                arg0->unk47 = 0;
                arg0->unk46 = (u8)(arg0->unk46 + 1);
            }
            break;
        case 0xfe:
            {
                arg0->unk46 = temp_v1 + 1;
            }
            break;
        default:
            {
                temp_v0_2 = arg0->unk18;
                    if (temp_v0_2 != NULL) {
                        arg0->unk46 = (u8)(arg0->unk46 + temp_v0_2(arg0));
                    } else {
                        arg0->unk46 = (u8)(arg0->unk46 + func_80096D8C(arg0));
                    }
            }
            break;
        }
    }
}
