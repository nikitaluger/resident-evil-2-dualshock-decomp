/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/**
 * Initialises one node of an actor's PARTS_W array. The node is chosen from the
 * actor id byte: node 16 normally, node 20 for odd ids below 10, and the next
 * node for id 0xE. The node is cleared, linked to part 11 (parent pointer plus
 * 0x48) and placed at (0, 0x96, 0); if the actor's 12-bit type code is 0x10 it
 * is placed at (-0xC8, 0x190, 0) instead.
 */
void initPlayerPartsNode(PartsOwnerView *pActor) {
    PartsNodeView *pParts;
    PartsNodeView *pNode;
    PartsNodeView *pParent;
    u8 partId;

    pParts = pActor->pParts;
    partId = pActor->id;
    pNode = pParts + 16;
    pParent = pParts + 11;
    if ((partId & 1) && (partId < 0xA)) {
        pNode = pParts + 20;
    }
    if (pActor->id == 0xE) {
        pNode++;
    }
    pNode->link = (s32)((u8 *)pParent + 0x48);
    pNode->beFlg = 0;
    pNode->parent = (s32)pParent;
    pNode->posX = 0;
    pNode->posY = 0x96;
    pNode->posZ = 0;
    if ((pActor->type & 0xFFF) == 0x10) {
        pNode->posY = 0x190;
        pNode->posX = -0xC8;
    }
}
