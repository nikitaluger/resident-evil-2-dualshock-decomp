/* identical to func_8004F49C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
int func_80050F58(void *pSca_dat);
s32 func_80050FA0(void *arg0);
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s8 unk_06;
    /* 0x07 */ u8 pad_07[0x7D];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 pad_88[4];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0xC8];
    /* 0x158 */ s16 unk_158;
    /* 0x15A */ s16 unk_15A;
    /* 0x15C */ u8 pad_15C[0xE];
    /* 0x16A */ s8 unk_16A;
} F49C_Ent;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 pad_08[2];
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s32 unk_0C;
} F49C_Sca;

s32 func_80050FA0(void *arg0);
int func_80050F58(void *pSca_dat);
extern s32 D_800CFB90[];

s32 func_8004F474(F49C_Ent *pEm, s32 R, F49C_Sca *pT_xz) {
    u32 Rise;
    u32 Flags;

    Flags = pT_xz->unk_0A >> 4;
    if ((Flags & 2) != 0) {
        if ((u32) (pEm->unk_84 - 250 - pT_xz->unk_00) > (u32) (pT_xz->unk_04 - 500)) {
            return 0;
        }
        if ((u32) (pEm->unk_8C + 650 - pT_xz->unk_02) > (u32) (pT_xz->unk_06 + 1300)) {
            return 0;
        }
    } else {
        if ((u32) (pEm->unk_8C - 250 - pT_xz->unk_02) > (u32) (pT_xz->unk_06 - 500)) {
            return 0;
        }
        if ((u32) (pEm->unk_84 + 650 - pT_xz->unk_00) > (u32) (pT_xz->unk_04 + 1300)) {
            return 0;
        }
    }

    Rise = (func_80050F58(pT_xz) - func_80050FA0(pT_xz)) / -1800;

    pEm->unk_05 = 7;
    if (pEm->unk_04 == 4) {
        pEm->unk_05 = 26;
    }
    pEm->unk_06 = 0;
    pEm->unk_15A = Rise - 1;
    pEm->unk_16A = 0;

    if ((Flags & 2) != 0) {
        if ((pEm->unk_8C - pT_xz->unk_02) < (s32) ((u16) pT_xz->unk_06 >> 1)) {
            pEm->unk_158 = 0xC00;
            if ((Flags & 1) != 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_8C = pT_xz->unk_02 - R;
        } else {
            pEm->unk_158 = 0x400;
            if ((Flags & 1) == 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_8C = pT_xz->unk_02 + pT_xz->unk_06 + R;
        }
    } else {
        if ((pEm->unk_84 - pT_xz->unk_00) < (s32) ((u16) pT_xz->unk_04 >> 1)) {
            pEm->unk_158 = 0;
            if ((Flags & 1) != 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_84 = pT_xz->unk_00 - R;
        } else {
            pEm->unk_158 = 0x800;
            if ((Flags & 1) == 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_84 = pT_xz->unk_00 + pT_xz->unk_04 + R;
        }
    }
    pEm->unk_00 |= 8;
    D_800CFB90[0] |= 0x40;
    return 1;
}
