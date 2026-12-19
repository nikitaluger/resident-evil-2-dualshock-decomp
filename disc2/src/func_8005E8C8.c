/* identical to func_8005E8F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S_Elem8005E8F0 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 pad_18[0x58];
    s32 unk_70;
    u8 pad_74[0x10];
    s16 unk_84;
} S_Elem8005E8F0;

typedef struct S_Obj8005E8F0 {
    u8 pad_00[0x10E];
    u16 unk_10E;
    u8 pad_110[0x88];
    S_Elem8005E8F0 *unk_198;
} S_Obj8005E8F0;

extern u8 D_800A8364[];
extern u8 D_800A8365[];

void func_8005E8C8(S_Obj8005E8F0 *arg0) {
    s32 temp_v1_10;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a2;
    s32 var_t1;
    s32 const404040;
    s32 constMask;
    s32 constOne;
    u16 temp_v1;
    S_Elem8005E8F0 *temp_a1;
    S_Elem8005E8F0 *temp_a0_2;
    S_Elem8005E8F0 *base;

    temp_v1 = arg0->unk_10E;
    if (temp_v1 & 0x100) {
        arg0->unk_10E = (u16)(temp_v1 & 0xFEFF);
        var_t1 = 7;
        const404040 = 0x404040;
        constMask = 0xFFFFFF;
        constOne = 1;
        var_a2 = 0xC;
        do {
            base = arg0->unk_198;
            temp_a1 = (S_Elem8005E8F0 *)((u8 *)base + (*(D_800A8364 + var_a2) * 0xAC));
            temp_a0_2 = (S_Elem8005E8F0 *)((u8 *)base + (*(D_800A8365 + var_a2) * 0xAC));
            if (temp_a1->unk_84 == 0) {
                temp_a1->unk_70 = const404040;
                temp_a0_2->unk_70 = const404040;
                if ((temp_a1->unk_70 & constMask) == const404040) {
                    temp_a1->unk_84 = constOne;
                    temp_v1_2 = temp_a1->unk_08;
                    temp_a1->unk_08 = temp_a0_2->unk_08;
                    temp_a0_2->unk_08 = temp_v1_2;
                    temp_v1_3 = temp_a1->unk_10;
                    temp_a1->unk_10 = temp_a0_2->unk_10;
                    temp_a0_2->unk_10 = temp_v1_3;
                    temp_v1_4 = temp_a1->unk_0C;
                    temp_a1->unk_0C = temp_a0_2->unk_0C;
                    temp_a0_2->unk_0C = temp_v1_4;
                    temp_v1_5 = temp_a1->unk_14;
                    temp_a1->unk_14 = temp_a0_2->unk_14;
                    temp_a0_2->unk_14 = temp_v1_5;
                }
            }
            if (temp_a1->unk_84 == constOne) {
                temp_a1->unk_70 = 0;
                temp_a0_2->unk_70 = 0x808080;
                if (!(temp_a1->unk_70 & constMask)) {
                    temp_a1->unk_84 = 2;
                    arg0->unk_10E &= 0xFEFF;
                    temp_v1_6 = temp_a1->unk_08;
                    temp_a1->unk_08 = temp_a0_2->unk_08;
                    temp_a0_2->unk_08 = temp_v1_6;
                    temp_v1_7 = temp_a1->unk_10;
                    temp_a1->unk_10 = temp_a0_2->unk_10;
                    temp_a0_2->unk_10 = temp_v1_7;
                    temp_v1_8 = temp_a1->unk_0C;
                    temp_a1->unk_0C = temp_a0_2->unk_0C;
                    temp_a0_2->unk_0C = temp_v1_8;
                    temp_v1_9 = temp_a1->unk_14;
                    temp_a1->unk_14 = temp_a0_2->unk_14;
                    temp_a0_2->unk_14 = temp_v1_9;
                    temp_v1_10 = temp_a1->unk_70;
                    temp_a1->unk_70 = temp_a0_2->unk_70;
                    temp_a0_2->unk_70 = temp_v1_10;
                    temp_a1->unk_04 &= ~2;
                    temp_a0_2->unk_00 = 0;
                }
            }
            var_t1 -= 1;
            var_a2 -= 2;
        } while (var_t1 != 0);
    }
}
