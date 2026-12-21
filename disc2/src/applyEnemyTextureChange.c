/* identical to func_8005F634 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */

typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef char CHAR;
typedef void VOID;

typedef struct MODEL_WORK { UCHAR pad[4]; } MODEL_WORK;
typedef struct PARTS_W { UCHAR pad0[4]; UCHAR Attribute; UCHAR pad1[0xAC - 5]; } PARTS_W;
typedef struct ENEMY_WORK
{
    UCHAR pad0[0x104];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR pad1[0x10E - 0x106];
    USHORT Type;
    UCHAR pad2[0x198 - 0x110];
    PARTS_W* pSin_parts_ptr;
} ENEMY_WORK;

#define PL_TYPE_TEX_CHG 0x100

extern VOID textureMoveAll(MODEL_WORK*, ULONG, ULONG, ULONG);
extern VOID textureMoveGt3(MODEL_WORK*, ULONG, ULONG, ULONG, UCHAR*);
extern VOID textureMoveGt4(MODEL_WORK*, ULONG, ULONG, ULONG, UCHAR*);

/**
 * Applies the alternate texture variant to an enemy model's parts when the
 * texture-change flag is set, then clears the flag.
 */
VOID applyEnemyTextureChange(register ENEMY_WORK* pEm)
{
    ULONG* pPartAttribute;    // Attribute of the part being retextured
    UCHAR bodyGt3[] =    // GT3 polygon ids, [0] = count
    {
        0x42,   // 0 //
        0x00,   // 1 //
        0x01,   // 2 //
        0x02,   // 3 //
        0x03,   // 4 //
        0x04,   // 5 //
        0x05,   // 6 //
        0x06,   // 7 //
        0x07,   // 8 //
        0x08,   // 9 //
        0x09,   // 10 //
        0x0A,   // 11 //
        0x0B,   // 12 //
        0x0C,   // 13 //
        0x0D,   // 14 //
        0x0E,   // 15 //
        0x0F,   // 16 //
        0x11,   // 17 //
        0x12,   // 18 //
        0x13,   // 19 //
        0x14,   // 20 //
        0x15,   // 21 //
        0x16,   // 22 //
        0x17,   // 23 //
        0x18,   // 24 //
        0x1A,   // 25 //
        0x1B,   // 26 //
        0x1C,   // 27 //
        0x1D,   // 28 //
        0x1E,   // 29 //
        0x1F,   // 30 //
        0x20,   // 31 //
        0x21,   // 32 //
        0x22,   // 33 //
        0x23,   // 34 //
        0x24,   // 35 //
        0x25,   // 36 //
        0x26,   // 37 //
        0x27,   // 38 //
        0x28,   // 39 //
        0x29,   // 40 //
        0x2A,   // 41 //
        0x2B,   // 42 //
        0x2C,   // 43 //
        0x2D,   // 44 //
        0x2E,   // 45 //
        0x2F,   // 46 //
        0x30,   // 47 //
        0x31,   // 48 //
        0x32,   // 49 //
        0x34,   // 50 //
        0x35,   // 51 //
        0x36,   // 52 //
        0x37,   // 53 //
        0x38,   // 54 //
        0x39,   // 55 //
        0x3A,   // 56 //
        0x3B,   // 57 //
        0x3C,   // 58 //
        0x3D,   // 59 //
        0x3E,   // 60 //
        0x3F,   // 61 //
        0x40,   // 62 //
        0x41,   // 63 //
        0x42,   // 64 //
        0x43,   // 65 //
        0x44    // 66 //
    };
    UCHAR bodyGt4[] =    // GT4 polygon ids, [0] = count
    {
        0x23,   // 0 //
        0x00,   // 1 //
        0x01,   // 2 //
        0x02,   // 3 //
        0x03,   // 4 //
        0x04,   // 5 //
        0x05,   // 6 //
        0x06,   // 7 //
        0x07,   // 8 //
        0x08,   // 9 //
        0x09,   // 10 //
        0x0A,   // 11 //
        0x0B,   // 12 //
        0x0C,   // 13 //
        0x0D,   // 14 //
        0x0E,   // 15 //
        0x0F,   // 16 //
        0x10,   // 17 //
        0x12,   // 18 //
        0x13,   // 19 //
        0x14,   // 20 //
        0x15,   // 21 //
        0x16,   // 22 //
        0x17,   // 23 //
        0x18,   // 24 //
        0x19,   // 25 //
        0x1A,   // 26 //
        0x1B,   // 27 //
        0x1C,   // 28 //
        0x1D,   // 29 //
        0x1E,   // 30 //
        0x1F,   // 31 //
        0x20,   // 32 //
        0x21,   // 33 //
        0x22,   // 34 //
        0x23    // 35 //
    };
    UCHAR faceGt3[] =    // GT3 polygon ids, [0] = count
    {
        0x1F,   // 0 //
        0x06,   // 1 //
        0x0D,   // 2 //
        0x0E,   // 3 //
        0x10,   // 4 //
        0x11,   // 5 //
        0x12,   // 6 //
        0x20,   // 7 //
        0x21,   // 8 //
        0x22,   // 9 //
        0x23,   // 10 //
        0x28,   // 11 //
        0x2B,   // 12 //
        0x2C,   // 13 //
        0x2D,   // 14 //
        0x2E,   // 15 //
        0x2F,   // 16 //
        0x30,   // 17 //
        0x31,   // 18 //
        0x32,   // 19 //
        0x3E,   // 20 //
        0x3F,   // 21 //
        0x44,   // 22 //
        0x45,   // 23 //
        0x46,   // 24 //
        0x47,   // 25 //
        0x4A,   // 26 //
        0x4B,   // 27 //
        0x4C,   // 28 //
        0x4D,   // 29 //
        0x4E,   // 30 //
        0x4F    // 31 //
    };
    UCHAR faceGt4[] =    // GT4 polygon ids, [0] = count
    {
        0x08,   // 0 //
        0x0A,   // 1 //
        0x0E,   // 2 //
        0x0F,   // 3 //
        0x10,   // 4 //
        0x22,   // 5 //
        0x23,   // 6 //
        0x24,   // 7 //
        0x25    // 8 //
    };
    UCHAR subGt3[] =    // GT3 polygon ids, [0] = count
    {
        0x0B,   // 0 //
        0x0A,   // 1 //
        0x0C,   // 2 //
        0x1C,   // 3 //
        0x1E,   // 4 //
        0x29,   // 5 //
        0x2A,   // 6 //
        0x2B,   // 7 //
        0x31,   // 8 //
        0x32,   // 9 //
        0x35,   // 10 //
        0x36    // 11 //
    };
    UCHAR subGt4[] =    // GT4 polygon ids, [0] = count
    {
        0x06,   // 0 //
        0x08,   // 1 //
        0x13,   // 2 //
        0x14,   // 3 //
        0x18,   // 4 //
        0x1B,   // 5 //
        0x1C    // 6 //
    };
    UCHAR chestGt3[] =    // GT3 polygon ids, [0] = count
    {
        0x05,   // 0 //
        0x00,   // 1 //
        0x01,   // 2 //
        0x02,   // 3 //
        0x03,   // 4 //
        0x04    // 5 //
    };
    UCHAR chestGt4[] =    // GT4 polygon ids, [0] = count
    {
        0x05,   // 0 //
        0x00,   // 1 //
        0x04,   // 2 //
        0x06,   // 3 //
        0x08,   // 4 //
        0x09    // 5 //
    };

    if ((pEm->Type & PL_TYPE_TEX_CHG) != 0)
    {
        pEm->Type &= (USHORT)~PL_TYPE_TEX_CHG;
        textureMoveAll((MODEL_WORK*)&pEm->pSin_parts_ptr[0xC].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        textureMoveAll((MODEL_WORK*)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        // pPartAttribute is set in two steps: the parts base, then that part's Attribute
        pPartAttribute = (ULONG*)pEm->pSin_parts_ptr;
        pPartAttribute = &((PARTS_W*)pPartAttribute)->Attribute;
        textureMoveGt3((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, bodyGt3);
        textureMoveGt4((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, bodyGt4);
        textureMoveAll((MODEL_WORK*)&pEm->pSin_parts_ptr[1].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        pPartAttribute = (ULONG*)pEm->pSin_parts_ptr;
        pPartAttribute = &((PARTS_W*)pPartAttribute)[2].Attribute;
        textureMoveGt3((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, chestGt3);
        textureMoveGt4((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, chestGt4);
        pPartAttribute = (ULONG*)pEm->pSin_parts_ptr;
        pPartAttribute = &((PARTS_W*)pPartAttribute)[5].Attribute;
        textureMoveGt3((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, chestGt3);
        textureMoveGt4((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, chestGt4);
        textureMoveAll((MODEL_WORK*)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        textureMoveAll((MODEL_WORK*)&pEm->pSin_parts_ptr[0xD].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 482);
        pPartAttribute = (ULONG*)pEm->pSin_parts_ptr;
        pPartAttribute = &((PARTS_W*)pPartAttribute)[8].Attribute;
        textureMoveGt3((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0xAC0046, pEm->Clut + 482, faceGt3);
        textureMoveGt4((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0xAC0046, pEm->Clut + 482, faceGt4);
        pPartAttribute = (ULONG*)pEm->pSin_parts_ptr;
        pPartAttribute = &((PARTS_W*)pPartAttribute)->Attribute;
        textureMoveGt3((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, subGt3);
        textureMoveGt4((MODEL_WORK*)pPartAttribute, pEm->Tpage + 2, 0, pEm->Clut + 482, subGt4);
    }
}
