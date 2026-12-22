#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif

u16 computeClut();
extern u8 g_statusIconTexTable;
extern u8 D_800AAE5D;
extern char D_800AAE5E[];
extern char D_800AAE5F[];
extern u8 D_800AAE60;
extern u8 D_800AAE61;
extern u8 D_800AAE64;
extern u8 D_800AAE65;
extern u8 g_statusIconSrcTable[10][4];
extern u8 gSelectedOption;

/**
 * Emits the status screen's two sprite banks: grey 0x14-byte sprite pairs at 0x80198700 whose UV/size
 * come from the g_statusIconTexTable table (selection driven by gSelectedOption), and 10 pairs at 0x80198A00 from
 * g_statusIconSrcTable. All sprites share the CLUT returned by computeClut(0, 0x1E4).
 */
void buildStatusSprites(void) {
  s32 __repair_entry_var_a0;
    gte_decl_u32_t0(temp_t0);
    s32 uvTableOffset;
    s32 spritePairCount;
    s32 iconIndex;
    s32 pairsLeft;
    s32 primBase;
    void *pSpr;

    primBase = 0x80198700;
    temp_t0 = computeClut(0, 0x1E4);
    spritePairCount = 13;
    if (gSelectedOption == 0xD) {
        g_statusIconTexTable = 0x2A;
        D_800AAE64 = 0;
        D_800AAE60 = 0;
        D_800AAE65 = 0xB4;
        D_800AAE61 = 0xB4;
        D_800AAE5D = 0xB4;
    } else {
        if ((u8) gSelectedOption >= 0xEU) {
            D_800AAE64 = 0x2C;
            D_800AAE60 = 0x2C;
            g_statusIconTexTable = 0x2C;
        } else if (gSelectedOption == 0xC) {
            D_800AAE64 = 0x58;
            D_800AAE60 = 0x58;
            g_statusIconTexTable = 0x58;
        } else {
            D_800AAE64 = 0;
            D_800AAE60 = 0;
            g_statusIconTexTable = 0;
        }
        D_800AAE5D = 0xC8;
        D_800AAE61 = 0xD6;
        D_800AAE65 = 0xEB;
    }
    uvTableOffset = spritePairCount << 2;
    do {
        uvTableOffset -= 4;
        __repair_entry_var_a0 = uvTableOffset;
        pairsLeft = 2;
        pSpr = primBase + 0xE;
loop_10:
        M2C_FIELD(pSpr, u8 *, -0xB) = 4;
        M2C_FIELD(pSpr, u8 *, -7) = 0x64;
        M2C_FIELD(pSpr, u8 *, -0xA) = 0x80;
        M2C_FIELD(pSpr, u8 *, -9) = 0x80;
        M2C_FIELD(pSpr, u8 *, -8) = 0x80;
        M2C_FIELD(pSpr, u8 *, -2) = (u8) (&g_statusIconTexTable)[__repair_entry_var_a0];
        M2C_FIELD(pSpr, u8 *, -1) = (u8) (&D_800AAE5D)[__repair_entry_var_a0];
        primBase += 0x14;
        M2C_FIELD(pSpr, u16 *, 2) = (s16) *(D_800AAE5E + __repair_entry_var_a0);
        pairsLeft -= 1;
        M2C_FIELD(pSpr, u16 *, 4) = (s16) *(D_800AAE5F + __repair_entry_var_a0);
        M2C_FIELD(pSpr, u16 *, 0) = temp_t0;
        pSpr += 0x14;
        if (pairsLeft != 0) {
            goto loop_10;
        }
    } while (uvTableOffset != 0);
    primBase = 0x80198A00;
    iconIndex = 10;
    do {
        iconIndex--;
        pairsLeft = 2;
        pSpr = primBase + 0xE;
loop_14:
        M2C_FIELD(pSpr, u8 *, -0xB) = 4;
        M2C_FIELD(pSpr, u8 *, -7) = 0x64;
        M2C_FIELD(pSpr, u8 *, -0xA) = 0x80;
        M2C_FIELD(pSpr, u8 *, -9) = 0x80;
        M2C_FIELD(pSpr, u8 *, -8) = 0x80;
        M2C_FIELD(pSpr, u8 *, -2) = (u8) g_statusIconSrcTable[iconIndex][0];
        M2C_FIELD(pSpr, u8 *, -1) = (u8) g_statusIconSrcTable[iconIndex][1];
        primBase += 0x14;
        M2C_FIELD(pSpr, u16 *, 2) = (s16) g_statusIconSrcTable[iconIndex][2];
        pairsLeft -= 1;
        M2C_FIELD(pSpr, u16 *, 4) = (s16) g_statusIconSrcTable[iconIndex][3];
        M2C_FIELD(pSpr, u16 *, 0) = temp_t0;
        pSpr += 0x14;
        if (pairsLeft != 0) {
            goto loop_14;
        }
    } while (iconIndex != 0);
}
