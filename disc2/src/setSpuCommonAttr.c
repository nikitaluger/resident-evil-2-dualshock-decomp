/* identical to func_8007CF04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { short left; short right; } SpuVolume;
typedef struct { SpuVolume volume; int reverb; int mix; } SpuExtAttr;
typedef struct SpuCommonAttr { u32 mask; SpuVolume mvol; SpuVolume mvolmode; SpuVolume mvolx; SpuExtAttr cd; SpuExtAttr ext; } SpuCommonAttr;
typedef struct { u8 pad0[0x180]; SpuVolume main_vol; u8 pad1[0x26]; u16 spucnt; u8 pad2[4]; SpuVolume cd_vol; SpuVolume ex_vol; } SPU_RXX;
extern SPU_RXX *gSpuRegisterBase;
#define SPUR(field) (gSpuRegisterBase->field)
#define SPUW(field, val) gSpuRegisterBase->field = (val)
#define SPU_VOL_MODE_MASK (1 << 15)
#define SPU_VOL_MAX 0x7F
#define SPU_CTRL_MASK_CD_AUDIO_ENABLE (1 << 0)
#define SPU_CTRL_MASK_EXT_AUDIO_ENABLE (1 << 1)
#define SPU_CTRL_MASK_CD_AUDIO_REVERB (1 << 2)
#define SPU_CTRL_MASK_EXT_AUDIO_REVERB (1 << 3)
#define SPU_VOL_MODE_DIRECT 0x0000
#define SPU_VOL_MODE_LINEARIncN 0x8000
#define SPU_VOL_MODE_LINEARIncR 0x9000
#define SPU_VOL_MODE_LINEARDecN 0xA000
#define SPU_VOL_MODE_LINEARDecR 0xB000
#define SPU_VOL_MODE_EXPIncN 0xC000
#define SPU_VOL_MODE_EXPIncR 0xD000
#define SPU_VOL_MODE_EXPDec 0xE000
#define SPU_VOICE_LINEARIncN 1
#define SPU_VOICE_LINEARIncR 2
#define SPU_VOICE_LINEARDecN 3
#define SPU_VOICE_LINEARDecR 4
#define SPU_VOICE_EXPIncN 5
#define SPU_VOICE_EXPIncR 6
#define SPU_VOICE_EXPDec 7
#define SPU_VOICE_DIRECT 0
#define SPU_COMMON_MVOLL (1 << 0)
#define SPU_COMMON_MVOLR (1 << 1)
#define SPU_COMMON_MVOLMODEL (1 << 2)
#define SPU_COMMON_MVOLMODER (1 << 3)
#define SPU_COMMON_RVOLL (1 << 4)
#define SPU_COMMON_RVOLR (1 << 5)
#define SPU_COMMON_CDVOLL (1 << 6)
#define SPU_COMMON_CDVOLR (1 << 7)
#define SPU_COMMON_CDREV (1 << 8)
#define SPU_COMMON_CDMIX (1 << 9)
#define SPU_COMMON_EXTVOLL (1 << 10)
#define SPU_COMMON_EXTVOLR (1 << 11)
#define SPU_COMMON_EXTREV (1 << 12)
#define SPU_COMMON_EXTMIX (1 << 13)

/**
 * Applies common SPU attributes (main/CD/external volumes and mix/reverb bits) to the SPU registers.
 * A zero mask applies all fields; otherwise only the bits selected in attr->mask are updated.
 */
void setSpuCommonAttr(SpuCommonAttr* attr) {
    u16 mvol_mode_left;
    u16 mvol_mode_right;
    u16 vol_total_left;
    u16 vol_total_right;
    u32 mask;
    s32 bSetAll;
    u16 cnt;

    vol_total_left = 0;
    vol_total_right = 0;
    mask = attr->mask;
    bSetAll = attr->mask == 0;

    if (bSetAll || mask & SPU_COMMON_MVOLL) {
        if (bSetAll || mask & SPU_COMMON_MVOLMODEL) {
            switch (attr->mvolmode.left) {
            case SPU_VOICE_LINEARIncN:
                mvol_mode_left = SPU_VOL_MODE_LINEARIncN;
                break;
            case SPU_VOICE_LINEARIncR:
                mvol_mode_left = SPU_VOL_MODE_LINEARIncR;
                break;
            case SPU_VOICE_LINEARDecN:
                mvol_mode_left = SPU_VOL_MODE_LINEARDecN;
                break;
            case SPU_VOICE_LINEARDecR:
                mvol_mode_left = SPU_VOL_MODE_LINEARDecR;
                break;
            case SPU_VOICE_EXPIncN:
                mvol_mode_left = SPU_VOL_MODE_EXPIncN;
                break;
            case SPU_VOICE_EXPIncR:
                mvol_mode_left = SPU_VOL_MODE_EXPIncR;
                break;
            case SPU_VOICE_EXPDec:
                mvol_mode_left = SPU_VOL_MODE_EXPDec;
                break;
            case SPU_VOICE_DIRECT:
                vol_total_left = attr->mvol.left;
                mvol_mode_left = SPU_VOL_MODE_DIRECT;
                break;
            default:
                vol_total_left = attr->mvol.left;
                mvol_mode_left = SPU_VOL_MODE_DIRECT;
                break;
            }
        } else {
            vol_total_left = attr->mvol.left;
            mvol_mode_left = SPU_VOL_MODE_DIRECT;
        }

        if (mvol_mode_left != SPU_VOL_MODE_DIRECT) {
            if (attr->mvol.left > SPU_VOL_MAX) {
                vol_total_left = SPU_VOL_MAX;
            } else if (attr->mvol.left < 0) {
                vol_total_left = 0;
            } else {
                vol_total_left = attr->mvol.left;
            }
        }
        vol_total_left &= ~SPU_VOL_MODE_MASK;
        SPUW(main_vol.left, (vol_total_left) | mvol_mode_left);
    }

    if (bSetAll || mask & SPU_COMMON_MVOLR) {
        if (bSetAll || mask & SPU_COMMON_MVOLMODER) {
            switch (attr->mvolmode.right) {
            case SPU_VOICE_LINEARIncN:
                mvol_mode_right = SPU_VOL_MODE_LINEARIncN;
                break;
            case SPU_VOICE_LINEARIncR:
                mvol_mode_right = SPU_VOL_MODE_LINEARIncR;
                break;
            case SPU_VOICE_LINEARDecN:
                mvol_mode_right = SPU_VOL_MODE_LINEARDecN;
                break;
            case SPU_VOICE_LINEARDecR:
                mvol_mode_right = SPU_VOL_MODE_LINEARDecR;
                break;
            case SPU_VOICE_EXPIncN:
                mvol_mode_right = SPU_VOL_MODE_EXPIncN;
                break;
            case SPU_VOICE_EXPIncR:
                mvol_mode_right = SPU_VOL_MODE_EXPIncR;
                break;
            case SPU_VOICE_EXPDec:
                mvol_mode_right = SPU_VOL_MODE_EXPDec;
                break;
            case SPU_VOICE_DIRECT:
                vol_total_right = attr->mvol.right;
                mvol_mode_right = SPU_VOL_MODE_DIRECT;
                break;
            default:
                vol_total_right = attr->mvol.right;
                mvol_mode_right = SPU_VOL_MODE_DIRECT;
                break;
            }
        } else {
            vol_total_right = attr->mvol.right;
            mvol_mode_right = SPU_VOL_MODE_DIRECT;
        }

        if (mvol_mode_right != SPU_VOL_MODE_DIRECT) {
            if (attr->mvol.right > SPU_VOL_MAX) {
                vol_total_right = SPU_VOL_MAX;
            } else if (attr->mvol.right < 0) {
                vol_total_right = 0;
            } else {
                vol_total_right = attr->mvol.right;
            }
        }
        vol_total_right &= ~SPU_VOL_MODE_MASK;
        SPUW(main_vol.right, vol_total_right | mvol_mode_right);
    }

    if (bSetAll || (mask & SPU_COMMON_CDVOLL)) {
        SPUW(cd_vol.left, attr->cd.volume.left);
    }

    if (bSetAll || (mask & SPU_COMMON_CDVOLR)) {
        SPUW(cd_vol.right, attr->cd.volume.right);
    }

    if (bSetAll || (mask & SPU_COMMON_EXTVOLL)) {
        SPUW(ex_vol.left, attr->ext.volume.left);
    }

    if (bSetAll || (mask & SPU_COMMON_EXTVOLR)) {
        SPUW(ex_vol.right, attr->ext.volume.right);
    }

    if (bSetAll || (mask & SPU_COMMON_CDREV)) {
        if (attr->cd.reverb == 0) {
            cnt = SPUR(spucnt);
            cnt &= ~SPU_CTRL_MASK_CD_AUDIO_REVERB;
            SPUW(spucnt, cnt);
        } else {
            cnt = SPUR(spucnt);
            cnt |= SPU_CTRL_MASK_CD_AUDIO_REVERB;
            SPUW(spucnt, cnt);
        }
    }

    if (bSetAll || (mask & SPU_COMMON_CDMIX)) {
        if (attr->cd.mix == 0) {
            cnt = SPUR(spucnt);
            cnt &= ~SPU_CTRL_MASK_CD_AUDIO_ENABLE;
            SPUW(spucnt, cnt);
        } else {
            cnt = SPUR(spucnt);
            cnt |= SPU_CTRL_MASK_CD_AUDIO_ENABLE;
            SPUW(spucnt, cnt);
        }
    }

    if (bSetAll || (mask & SPU_COMMON_EXTREV)) {
        if (attr->ext.reverb == 0) {
            cnt = SPUR(spucnt);
            cnt &= ~SPU_CTRL_MASK_EXT_AUDIO_REVERB;
            SPUW(spucnt, cnt);
        } else {
            cnt = SPUR(spucnt);
            cnt |= SPU_CTRL_MASK_EXT_AUDIO_REVERB;
            SPUW(spucnt, cnt);
        }
    }

    if (bSetAll || (mask & SPU_COMMON_EXTMIX)) {
        if (attr->ext.mix == 0) {
            cnt = SPUR(spucnt);
            cnt &= ~SPU_CTRL_MASK_EXT_AUDIO_ENABLE;
            SPUW(spucnt, cnt);
        } else {
            cnt = SPUR(spucnt);
            cnt |= SPU_CTRL_MASK_EXT_AUDIO_ENABLE;
            SPUW(spucnt, cnt);
        }
    }
}
