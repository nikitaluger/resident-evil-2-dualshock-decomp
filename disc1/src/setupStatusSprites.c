#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif

u16 getClut();
extern u8 D_800AAEA0;
extern u8 D_800AAEA1;
extern char D_800AAEA2[];
extern char D_800AAEA3[];
extern u8 D_800AAEA4;
extern u8 D_800AAEA5;
extern u8 D_800AAEA8;
extern u8 D_800AAEA9;
extern u8 D_800AAED4[10][4];
extern u8 D_800CFC00;

/**
 * Builds the status screen's sprite primitives: fills 13 pairs of grey 0x14-byte sprites at 0x80198700
 * from the UV/size table at D_800AAEA0 and 10 pairs at 0x80198A00 from D_800AAED4, all sharing the
 * CLUT from getClut(0, 0x1E4). D_800CFC00 selects which UV/size entries the first table uses.
 */
void setupStatusSprites(void) {
  s32 __repair_entry_var_a0;
    gte_decl_u32_t0(temp_t0);
    s32 tableOfs;
    s32 pairCount;
    s32 iconNo;
    s32 pairLeft;
    s32 primBase;
    void *pSpr;

    primBase = 0x80198700;
    temp_t0 = getClut(0, 0x1E4);
    pairCount = 13;
    if (D_800CFC00 == 0xD) {
        D_800AAEA0 = 0x2A;
        D_800AAEA8 = 0;
        D_800AAEA4 = 0;
        D_800AAEA9 = 0xB4;
        D_800AAEA5 = 0xB4;
        D_800AAEA1 = 0xB4;
    } else {
        if ((u8) D_800CFC00 >= 0xEU) {
            D_800AAEA8 = 0x2C;
            D_800AAEA4 = 0x2C;
            D_800AAEA0 = 0x2C;
        } else if (D_800CFC00 == 0xC) {
            D_800AAEA8 = 0x58;
            D_800AAEA4 = 0x58;
            D_800AAEA0 = 0x58;
        } else {
            D_800AAEA8 = 0;
            D_800AAEA4 = 0;
            D_800AAEA0 = 0;
        }
        D_800AAEA1 = 0xC8;
        D_800AAEA5 = 0xD6;
        D_800AAEA9 = 0xEB;
    }
    tableOfs = pairCount << 2;
    do {
        tableOfs -= 4;
        __repair_entry_var_a0 = tableOfs;
        pairLeft = 2;
        pSpr = primBase + 0xE;
loop_10:
        M2C_FIELD(pSpr, u8 *, -0xB) = 4;
        M2C_FIELD(pSpr, u8 *, -7) = 0x64;
        M2C_FIELD(pSpr, u8 *, -0xA) = 0x80;
        M2C_FIELD(pSpr, u8 *, -9) = 0x80;
        M2C_FIELD(pSpr, u8 *, -8) = 0x80;
        M2C_FIELD(pSpr, u8 *, -2) = (u8) (&D_800AAEA0)[__repair_entry_var_a0];
        M2C_FIELD(pSpr, u8 *, -1) = (u8) (&D_800AAEA1)[__repair_entry_var_a0];
        primBase += 0x14;
        M2C_FIELD(pSpr, u16 *, 2) = (s16) *(D_800AAEA2 + __repair_entry_var_a0);
        pairLeft -= 1;
        M2C_FIELD(pSpr, u16 *, 4) = (s16) *(D_800AAEA3 + __repair_entry_var_a0);
        M2C_FIELD(pSpr, u16 *, 0) = temp_t0;
        pSpr += 0x14;
        if (pairLeft != 0) {
            goto loop_10;
        }
    } while (tableOfs != 0);
    primBase = 0x80198A00;
    iconNo = 10;
    do {
        iconNo--;
        pairLeft = 2;
        pSpr = primBase + 0xE;
loop_14:
        M2C_FIELD(pSpr, u8 *, -0xB) = 4;
        M2C_FIELD(pSpr, u8 *, -7) = 0x64;
        M2C_FIELD(pSpr, u8 *, -0xA) = 0x80;
        M2C_FIELD(pSpr, u8 *, -9) = 0x80;
        M2C_FIELD(pSpr, u8 *, -8) = 0x80;
        M2C_FIELD(pSpr, u8 *, -2) = (u8) D_800AAED4[iconNo][0];
        M2C_FIELD(pSpr, u8 *, -1) = (u8) D_800AAED4[iconNo][1];
        primBase += 0x14;
        M2C_FIELD(pSpr, u16 *, 2) = (s16) D_800AAED4[iconNo][2];
        pairLeft -= 1;
        M2C_FIELD(pSpr, u16 *, 4) = (s16) D_800AAED4[iconNo][3];
        M2C_FIELD(pSpr, u16 *, 0) = temp_t0;
        pSpr += 0x14;
        if (pairLeft != 0) {
            goto loop_14;
        }
    } while (iconNo != 0);
}
