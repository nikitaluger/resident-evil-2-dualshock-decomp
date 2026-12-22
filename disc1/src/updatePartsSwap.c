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

extern u8 gEnemyPartPairIdx[];
extern u8 gEnemyPartPairs[];

/**
 * Cross-fades paired body parts and exchanges their model/texture pointers and polygon colours. While
 * the work object's Type flag 0x200 is set, seven part pairs are stepped: a part's colour is faded up
 * while its partner fades down, the pair's TMD/packet pointers are swapped at the midpoint, and when
 * the reverse fade reaches zero the trigger flag is cleared and the part handover is completed.
 */
void updatePartsSwap(S_Obj8005E8F0 *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a2;
    s32 pairCount;
    s32 const10101;
    s32 constMask;
    s32 constOne;
    S_Elem8005E8F0 *temp_a1;
    S_Elem8005E8F0 *temp_a0_2;
    S_Elem8005E8F0 *base;

    if (arg0->unk_10E & 0x200) {
        pairCount = 7;
        const10101 = 0x10101;
        constMask = 0xFFFFFF;
        constOne = 1;
        var_a2 = 0xC;
        do {
            base = arg0->unk_198;
            temp_a1 = (S_Elem8005E8F0 *)((u8 *)base + (*(gEnemyPartPairIdx + var_a2) * 0xAC));
            temp_a0_2 = (S_Elem8005E8F0 *)((u8 *)base + (*(gEnemyPartPairs + var_a2) * 0xAC));
            if (temp_a1->unk_84 == 0) {
                temp_a1->unk_70 += const10101;
                temp_a0_2->unk_70 -= const10101;
                if ((temp_a1->unk_70 & constMask) == 0x404040) {
                    temp_a1->unk_84 = constOne;
                    temp_v1 = temp_a1->unk_08;
                    temp_a1->unk_08 = temp_a0_2->unk_08;
                    temp_a0_2->unk_08 = temp_v1;
                    temp_v1_2 = temp_a1->unk_10;
                    temp_a1->unk_10 = temp_a0_2->unk_10;
                    temp_a0_2->unk_10 = temp_v1_2;
                    temp_v1_3 = temp_a1->unk_0C;
                    temp_a1->unk_0C = temp_a0_2->unk_0C;
                    temp_a0_2->unk_0C = temp_v1_3;
                    temp_v1_4 = temp_a1->unk_14;
                    temp_a1->unk_14 = temp_a0_2->unk_14;
                    temp_a0_2->unk_14 = temp_v1_4;
                }
            }
            if (temp_a1->unk_84 == constOne) {
                temp_a1->unk_70 += 0xFFFEFEFF;
                temp_a0_2->unk_70 += const10101;
                if (!(temp_a1->unk_70 & constMask)) {
                    temp_a1->unk_84 = 2;
                    arg0->unk_10E &= 0xFDFF;
                    temp_v1_5 = temp_a1->unk_08;
                    temp_a1->unk_08 = temp_a0_2->unk_08;
                    temp_a0_2->unk_08 = temp_v1_5;
                    temp_v1_6 = temp_a1->unk_10;
                    temp_a1->unk_10 = temp_a0_2->unk_10;
                    temp_a0_2->unk_10 = temp_v1_6;
                    temp_v1_7 = temp_a1->unk_0C;
                    temp_a1->unk_0C = temp_a0_2->unk_0C;
                    temp_a0_2->unk_0C = temp_v1_7;
                    temp_v1_8 = temp_a1->unk_14;
                    temp_a1->unk_14 = temp_a0_2->unk_14;
                    temp_a0_2->unk_14 = temp_v1_8;
                    temp_v1_9 = temp_a1->unk_70;
                    temp_a1->unk_70 = temp_a0_2->unk_70;
                    temp_a0_2->unk_70 = temp_v1_9;
                    temp_a1->unk_04 &= ~2;
                    temp_a0_2->unk_00 = 0;
                }
            }
            pairCount -= 1;
            var_a2 -= 2;
        } while (pairCount != 0);
    }
}
