extern u16 D_800C440C;
extern u16 D_800C440E;
extern u16 D_800C4412;
extern u16 D_800C4414;
extern s16 D_800CBCD4[];
extern u8 D_800D4C80[];
extern s16 D_800D6C40;
extern u8 *D_800D7848;
extern u8 D_800DCC34;
extern u8 D_800DCC35;
extern u8 D_800DCC3A;
extern u8 D_800DCC3B;
extern u8 D_800DCC3D;
extern u8 D_800DCC3E;
extern u8 D_800DCC44;
extern u16 D_800DCC46;
extern s16 D_800DCC4A;
extern s16 D_800DCCB4[];
extern u8 *D_800EA250[];
extern u16 D_800EAEA0;
extern u16 D_800EAEA2;

typedef struct {
    u8 pad[0x58];
    u16 unk58;
    u16 unk5A;
} DCCEntry;

void func_80083760(s32 arg0, s16 arg1) {
    s32 a1;
    s32 a2;
    s32 a3;
s32 __repair_phase_a3;
    s32 idx;
    s32 mask;
    s32 mask2;
    u16 v;
    u8 val18;
    DCCEntry *entry;

    val18 = D_800D7848[0x18];
    __repair_phase_a3 = ((((val18 << 14) - val18) * D_800DCC34) / 16129) * D_800DCC3A * D_800DCC3D;
    a2 = (u32)__repair_phase_a3 / 16129;

    v = D_800DCC46;
    do { do { entry = (DCCEntry *)(D_800EA250[v & 0xFF] + ((v >> 8) * 0xB0)); } while (0); } while (0);
    a3 = a2;
    if ((s16)v != 0x21) {
        a3 = (u32)(a2 * entry->unk58) / 127;
        a2 = (u32)(a2 * entry->unk5A) / 127;
    }

    if (D_800DCC3E < 0x40) {
        a1 = (u32)(a2 * D_800DCC3E) / 63;
        a2 = a3;
    } else {
        a1 = a2;
        a2 = (u32)(a3 * (0x7F - D_800DCC3E)) / 63;
    }

    if (D_800DCC3B < 0x40) {
        a1 = (u32)(a1 * D_800DCC3B) / 63;
    } else {
        a2 = (u32)(a2 * (0x7F - D_800DCC3B)) / 63;
    }

    if (D_800DCC35 < 0x40) {
        a1 = (u32)(a1 * D_800DCC35) / 63;
    } else {
        a2 = (u32)(a2 * (0x7F - D_800DCC35)) / 63;
    }

    if (D_800D6C40 == 1) {
        if ((u32)a2 < (u32)a1) {
            a2 = a1;
        } else {
            a1 = a2;
        }
    }

    if ((s16)D_800DCC46 != 0x21) {
        a2 = (u32)(a2 * a2) / 16383;
        a1 = (u32)(a1 * a1) / 16383;
    }

    (void)&idx;
    idx = D_800DCC4A * 8;
    D_800DCCB4[idx] = arg1;
    D_800DCCB4[idx - 2] = (s16)a2;
    D_800DCCB4[idx - 1] = (s16)a1;

    D_800D4C80[D_800DCC4A] |= 7;

    *(s16 *)((u8 *)D_800CBCD4 + D_800DCC4A * 0x36) = arg1;

    if (D_800DCC4A < 0x10) {
        mask = 1 << D_800DCC4A;
        mask2 = 0;
    } else {
        mask = 0;
        mask2 = 1 << (D_800DCC4A - 0x10);
    }

    if (D_800DCC44 & 4) {
        D_800C4412 |= mask;
        D_800C4414 |= mask2;
    } else {
        D_800C4412 &= ~mask;
        D_800C4414 &= ~mask2;
    }

    D_800C440C |= mask;
    D_800C440E |= mask2;
    D_800EAEA0 &= ~D_800C440C;
    D_800EAEA2 &= ~D_800C440E;
}
