/* identical to func_8001D300 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct Slot_8001D300 {
    u8 unk00;
    s8 unk01;
    u8 pad02[0x16];
    u16 unk18;
    u8 unk1A;
    u8 pad1B;
    u8 unk1C;
    u8 pad1D[0x5F];
} Slot_8001D300;

typedef struct Slot_800D8D08 {
    u16 f0;
    u8 pad[122];
} Slot_800D8D08;

extern Slot_8001D300 D_800D8CA8[];
extern Slot_800D8D08 D_800D8CC0[];
extern Slot_8001D300 *D_800DCB88;
extern s32 D_800CFB94;
extern void (*D_8009D824[])(void);
void func_8001D68C(s32 arg0);

void func_8001D300(void) {
    Slot_8001D300 *temp_v0;
    Slot_8001D300 *temp_v0_2;
    Slot_8001D300 *temp_v0_3;
    Slot_8001D300 *temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_a0;
    s32 temp_a0_2;
    u8 temp_v1_2;
    u8 temp_v1_4;
    u8 *temp_s0;
    register Slot_8001D300 *base;
    Slot_8001D300 *slot;

    base = D_800D8CA8;
    temp_s0 = (u8 *)base + 0x2E80;
    if (D_800CFB94 & 0x10000000) {
        D_800DCB88 = base;
        do {
            temp_a0 = D_800DCB88->unk1C;
            temp_v1 = temp_a0 & 0xFF;
            if (((temp_v1 == 0x1A) || (temp_v1 == 0x1C) || (temp_v1 == 0x28) || ((u32)(temp_a0 - 0x15) < 2U) || (temp_v1 == 1))) {
                slot = D_800DCB88;
                if (slot->unk18 & 0x8000) {
                    temp_v1_2 = slot->unk1A;
                    if ((temp_v1_2 != 0) && (D_800D8CC0[temp_v1_2].f0 == 0)) {
                        slot->unk01 = 0;
                        slot->unk00 = 0;
                        slot->unk18 = 0;
                    }
                    D_8009D824[D_800DCB88->unk00]();
                }
            }
            temp_v0 = (Slot_8001D300 *)((u8 *)D_800DCB88 + 0x7C);
            D_800DCB88 = temp_v0;
        } while ((u32)temp_v0 < (u32)temp_s0);
        D_800DCB88 = base;
        do {
            temp_a0_2 = D_800DCB88->unk1C;
            temp_v1_3 = temp_a0_2 & 0xFF;
            if ((temp_v1_3 == 0x1A) || (temp_v1_3 == 0x1C) || (temp_v1_3 == 0x28) || ((u32)(temp_a0_2 - 0x15) < 2U)) {
                slot = D_800DCB88;
                if (slot->unk18 & 0x4000) {
                    slot->unk18 = 0xA003;
                    D_8009D824[slot->unk00]();
                }
                if (D_800DCB88->unk18 & 0x8000) {
                    func_8001D68C(0);
                }
            }
            temp_v0_2 = (Slot_8001D300 *)((u8 *)D_800DCB88 + 0x7C);
            D_800DCB88 = temp_v0_2;
        } while ((u32)temp_v0_2 < (u32)temp_s0);
    } else {
        D_800DCB88 = base;
        do {
            slot = D_800DCB88;
            if (slot->unk18 & 0x8000) {
                temp_v1_4 = slot->unk1A;
                if ((temp_v1_4 != 0) && (D_800D8CC0[temp_v1_4].f0 == 0)) {
                    slot->unk01 = 0;
                    slot->unk00 = 0;
                    slot->unk18 = 0;
                }
                D_8009D824[D_800DCB88->unk00]();
            }
            temp_v0_3 = (Slot_8001D300 *)((u8 *)D_800DCB88 + 0x7C);
            D_800DCB88 = temp_v0_3;
        } while ((u32)temp_v0_3 < (u32)temp_s0);
        D_800DCB88 = base;
        do {
            Slot_8001D300 *slot4;
            slot4 = D_800DCB88;
            if (slot4->unk18 & 0x4000) {
                slot4->unk18 = 0xA003;
                D_8009D824[slot4->unk00]();
            }
            if (D_800DCB88->unk18 & 0x8000) {
                func_8001D68C(0);
            }
            temp_v0_4 = (Slot_8001D300 *)((u8 *)D_800DCB88 + 0x7C);
            D_800DCB88 = temp_v0_4;
        } while ((u32)temp_v0_4 < (u32)temp_s0);
    }
}
