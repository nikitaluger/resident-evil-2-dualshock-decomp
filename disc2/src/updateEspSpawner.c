/* identical to updateEspSpawner in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

s32 spawnEsp();
extern char gEspWorkArray[];
extern void *gEspWork;

/**
 * Advances the ESP (effect sprite) work entry: once its spawn counter matures it packs the effect
 * parameters and asks spawnEsp for a free slot, copying the frame/type fields into the new ESP, and it
 * slows the effect down and clears fields as the animation ages.
 */
void updateEspSpawner(void) {
    s32 var_a0;
    s8 frame;
    u32 espIdx1;
    u32 espIdx2;
    void *pEsp;
    void *temp_a0_2;

    if (M2C_FIELD(gEspWork, u8 *, 0xB) != 0) {
        frame = M2C_FIELD(gEspWork, s8 *, 0x1B);
        if ((frame < 0xA) && (M2C_FIELD(gEspWork, u8 *, 0x21) == M2C_FIELD(gEspWork, u8 *, 2))) {
            M2C_FIELD(gEspWork, s8 *, 0x1B) = (s8) (frame + 1);
            if (M2C_FIELD(gEspWork, s8 *, 0x1B) >= 6) {
              s32 espId1;
                espId1 = (M2C_FIELD(gEspWork, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspWork, u8 *, 0x1E) << 0x10) | ((M2C_FIELD(gEspWork, u16 *, 0x3A) * 0x320) / 1000);
              espIdx1 = spawnEsp(espId1, M2C_FIELD(gEspWork, s16 *, 0x22), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C) & 0xFF;
            } else {
              s32 espId2;
                espId2 = (M2C_FIELD(gEspWork, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspWork, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspWork, u16 *, 0x3A);
              espIdx1 = spawnEsp(espId2, M2C_FIELD(gEspWork, s16 *, 0x22), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C) & 0xFF;
            }
            if (espIdx1 < 0xFFU) {
                pEsp = (espIdx1 * 0x7C) + gEspWorkArray;
                M2C_FIELD(pEsp, u8 *, 0x1D) = (u8) M2C_FIELD(gEspWork, u8 *, 0x1D);
                M2C_FIELD(pEsp, u8 *, 0x1B) = (u8) M2C_FIELD(gEspWork, s8 *, 0x1B);
            }
        }
        if ((u8) M2C_FIELD(gEspWork, u8 *, 0x21) >= 0x13U) {
            M2C_FIELD(gEspWork, u16 *, 0x3A) = (u16) ((M2C_FIELD(gEspWork, u16 *, 0x3A) * 0x3D4) / 1000);
            M2C_FIELD(gEspWork, s8 *, 0x9) = 0;
        }
        if ((u8) M2C_FIELD(gEspWork, u8 *, 0x21) >= 0x15U) {
            M2C_FIELD(gEspWork, s16 *, 0xE) = 0;
        }
    } else if (M2C_FIELD(gEspWork, u8 *, 0x21) == M2C_FIELD(gEspWork, u8 *, 2)) {
        espIdx2 = spawnEsp((M2C_FIELD(gEspWork, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspWork, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspWork, u16 *, 0x3A), M2C_FIELD(gEspWork, s16 *, 0x22), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C) & 0xFF;
        if (espIdx2 < 0xFFU) {
            pEsp = (espIdx2 * 0x7C) + gEspWorkArray;
            M2C_FIELD(pEsp, u8 *, 0x1D) = (u8) M2C_FIELD(gEspWork, u8 *, 0x1D);
            M2C_FIELD(pEsp, u8 *, 0x1B) = (u8) M2C_FIELD(gEspWork, s8 *, 0x1B);
        }
    }
}
