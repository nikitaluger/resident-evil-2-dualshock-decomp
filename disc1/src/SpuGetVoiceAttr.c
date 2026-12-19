typedef struct { s16 left; s16 right; } SpuVolume;
typedef struct {
    u32 voice;
    u32 mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    u16 pitch;
    u16 note;
    u16 sample_note;
    s16 envx;
    u32 addr;
    u32 loop_addr;
    s32 a_mode;
    s32 s_mode;
    s32 r_mode;
    u16 ar;
    u16 dr;
    u16 sr;
    u16 rr;
    u16 sl;
    u16 adsr1;
    u16 adsr2;
} SpuVoiceAttr;
typedef union { volatile u16 raw[0x100]; } SpuUnion;
extern SpuUnion *spuRegs;
extern s32 gSpuAddrShift;
extern u16 gSpuVoiceNote[];
extern s32 spuPitchToNote(s16, s32, u16);
static inline void SpuNGetVoiceAttr(s32 vNum, SpuVoiceAttr* arg) {
#define ADDR_SHIFT gSpuAddrShift
    s16 var_a0;
    gva_decl_va1(var_a1);
    s32 temp_s2;
    s32 note;
    u16 adsr0;
    u16 adsr1;
    gva_decl_voll(voll);
    u16 volr;
    s32 temp_t0;

    var_a1 = 0;
    voll = spuRegs->raw[vNum * 8];
    volr = spuRegs->raw[vNum * 8 + 1];
    temp_s2 = vNum * 8;
    temp_t0 = vNum * 2;

    if (voll & 0x8000) {
        switch (voll & 0xF000) {
        case 0x8000: var_a1 = 1; break;
        case 0x9000: var_a1 = 2; break;
        case 0xA000: var_a1 = 3; break;
        case 0xB000: var_a1 = 4; break;
        case 0xC000: var_a1 = 5; break;
        case 0xD000: var_a1 = 6; break;
        case 0xE000: var_a1 = 7; break;
        case 0xF000: var_a1 = 7; break;
        }
        voll &= 0xFFF;
    }

    var_a0 = 0;
    if (volr & 0x8000) {
        switch (volr & 0xF000) {
        case 0x8000: var_a0 = 1; break;
        case 0x9000: var_a0 = 2; break;
        case 0xA000: var_a0 = 3; break;
        case 0xB000: var_a0 = 4; break;
        case 0xC000: var_a0 = 5; break;
        case 0xD000: var_a0 = 6; break;
        case 0xE000: var_a0 = 7; break;
        case 0xF000: var_a0 = 7; break;
        }
        volr &= 0xFFF;
    }

    {
        u32 x = 0x8000;
        u32 y = voll;
        if (voll >= 0x4000) {
            arg->volume.left = y - x;
        } else {
            arg->volume.left = voll;
        }
    }
    {
        u32 x = 0x8000;
        u32 y = volr;
        if (volr >= 0x4000) {
            arg->volume.right = y - x;
        } else {
            arg->volume.right = volr;
        }
    }
    arg->volmode.right = var_a0;
    arg->volmode.left = var_a1;
    arg->volumex.left = spuRegs->raw[temp_t0 + 0x100];
    arg->volumex.right = spuRegs->raw[temp_t0 + 0x101];
    arg->pitch = spuRegs->raw[temp_s2 + 2];
    {
        gva_decl_ctr(ctr);
        ctr = gSpuVoiceNote[vNum];
        note = spuPitchToNote(ctr >> 8, ctr & 0xFF, arg->pitch);
    }
    if (note >= 0) {
        arg->note = note;
    } else {
        arg->note = 0;
    }
    arg->sample_note = gSpuVoiceNote[vNum];
    arg->envx = spuRegs->raw[temp_s2 + 6];
    arg->addr = spuRegs->raw[temp_s2 + 3] << ADDR_SHIFT;
    arg->loop_addr = spuRegs->raw[temp_s2 + 7] << ADDR_SHIFT;
    adsr0 = spuRegs->raw[temp_s2 + 4];
    adsr1 = spuRegs->raw[temp_s2 + 5];
    if (adsr0 & 0x8000) {
        arg->a_mode = 5;
    } else {
        arg->a_mode = 1;
    }
    if ((adsr1 & 0xE000) == 0xC000) {
        arg->s_mode = 7;
    } else if ((adsr1 & 0xE000) == 0x8000) {
        arg->s_mode = 5;
    } else if ((adsr1 & 0xE000) == 0x4000) {
        arg->s_mode = 3;
    } else {
        arg->s_mode = 1;
    }
    if (adsr1 & 0x20) {
        arg->r_mode = 7;
    } else {
        arg->r_mode = 3;
    }
    arg->ar = (adsr0 >> 8) & 0x3f;
    arg->dr = (adsr0 & 0xF0) >> 4;
    arg->sr = (adsr1 >> 6) & 0x7f;
    arg->rr = adsr1 & 0x1F;
    arg->sl = adsr0 & 0xF;
    arg->adsr1 = adsr0;
    arg->adsr2 = adsr1;
#undef ADDR_SHIFT
}
/**
 * Reads the SPU hardware registers for the first voice selected in arg->voice and fills in that
 * voice's attributes: volume and volume modes, pitch/note, envelope rates and modes, and sample
 * addresses. Returns nothing; leaves the struct untouched when no voice bit is set.
 */
void SpuGetVoiceAttr(SpuVoiceAttr* arg) {
    s32 voice;
    s32 i;
    voice = -1;
    for (i = 0; i < 24; i++) {
        if (arg->voice & (1 << i)) {
            voice = i;
            break;
        }
    }
    if (voice != -1) {
        SpuNGetVoiceAttr(voice, arg);
    }
}
