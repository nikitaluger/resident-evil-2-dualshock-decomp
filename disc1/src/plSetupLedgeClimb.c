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

s32 scaGetFloorLowY(void *arg0);
int scaGetTypeHeight(void *pSca_dat);
extern s32 gGameStatusFlags[];

/**
 * Checks whether the player can climb a ledge given the actor's position and a collision rectangle,
 * and if so sets up the climb: it rejects positions out of reach, computes the climb height from the
 * two surface heights, and writes the facing angle, rise and grab flags while snapping the actor to
 * the ledge edge. Returns 1 when the climb was set up, 0 otherwise.
 */
s32 plSetupLedgeClimb(F49C_Ent *pEm, s32 radius, F49C_Sca *pT_xz) {
    u32 rise;
    u32 flags;

    flags = pT_xz->unk_0A >> 4;
    if ((flags & 2) != 0) {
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

    rise = (scaGetTypeHeight(pT_xz) - scaGetFloorLowY(pT_xz)) / -1800;

    pEm->unk_05 = 7;
    if (pEm->unk_04 == 4) {
        pEm->unk_05 = 26;
    }
    pEm->unk_06 = 0;
    pEm->unk_15A = rise - 1;
    pEm->unk_16A = 0;

    if ((flags & 2) != 0) {
        if ((pEm->unk_8C - pT_xz->unk_02) < (s32) ((u16) pT_xz->unk_06 >> 1)) {
            pEm->unk_158 = 0xC00;
            if ((flags & 1) != 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_8C = pT_xz->unk_02 - radius;
        } else {
            pEm->unk_158 = 0x400;
            if ((flags & 1) == 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_8C = pT_xz->unk_02 + pT_xz->unk_06 + radius;
        }
    } else {
        if ((pEm->unk_84 - pT_xz->unk_00) < (s32) ((u16) pT_xz->unk_04 >> 1)) {
            pEm->unk_158 = 0;
            if ((flags & 1) != 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_84 = pT_xz->unk_00 - radius;
        } else {
            pEm->unk_158 = 0x800;
            if ((flags & 1) == 0) {
                pEm->unk_16A = 1;
            }
            pEm->unk_84 = pT_xz->unk_00 + pT_xz->unk_04 + radius;
        }
    }
    pEm->unk_00 |= 8;
    gGameStatusFlags[0] |= 0x40;
    return 1;
}
