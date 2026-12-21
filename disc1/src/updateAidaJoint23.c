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

/* Joint head descriptor (JH_HEAD, 0x38 bytes): the two part numbers it covers,
 * the vertex count, and the source/destination vertex and normal pointers. */
typedef struct AidaJhHead {
    u8 Parts0_no;
    u8 Parts1_no;
    u16 Vn_num;
    void *p0Vec;
    void *p0Nor;
    void *p0Ovec;
    void *p0Onor;
    u8 Parts0_off[8];
    void *p1Vec;
    void *p1Nor;
    void *p1Ovec;
    void *p1Onor;
    u8 Parts1_off[8];
    void *pJh;              /* joint blend table (JH_TBL entries) */
} AidaJhHead;

/* One joint part record (PARTS_W), 0xAC bytes. Only the leading fields are
 * known here; the remainder is the part's free work area. */
typedef struct AidaParts {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    s16 pad2A;
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad38[0xAC - 0x38];
} AidaParts;

/* Partial enemy work view: the joint parts array base at 0x198. */
typedef struct AidaEnemyWork {
    u8 pad00[0x198];
    AidaParts *pSinParts;
} AidaEnemyWork;

extern AidaJhHead gAidaJointVertexBuf23;

void jointsTrans(AidaEnemyWork *pEm, AidaParts *pPart, AidaJhHead *pJhh);
void sortJointPart(AidaEnemyWork *pEm, AidaParts *pPart);

/**
 * Transforms and draws the Aida joint pair 2/3 of an enemy. Part 2 of the parts
 * array is the pair's base (gAidaJointVertexBuf23 covers parts 2 and 3), so the joint's
 * vertices and normals are run through the GTE from there, and the part is then
 * sorted and its TMD packets submitted for drawing.
 */
void updateAidaJoint23(AidaEnemyWork *pEm)
{
    AidaParts *pPart;

    pPart = &pEm->pSinParts[2];
    jointsTrans(pEm, pPart, &gAidaJointVertexBuf23);
    sortJointPart(pEm, pPart);
}
