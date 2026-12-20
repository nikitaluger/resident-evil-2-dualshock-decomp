typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 ver_top;
    u32 n_ver;
    u32 nor_top;
    u32 n_nor;
    u32 prim_top;
    u32 n_poly;
    u32 extra;
} TMD_MEM;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    s16 Old_x;
    s16 Old_y;
    s16 Old_z;
    s16 Old_x2;
    s16 Old_y2;
    s16 Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 Parts_no;
    s8 Timer1;
    s8 Timer2;
    u8 Sabun_flg;
    s16 Rot_x;
    s16 Rot_y;
    s16 Rot_z;
    s16 Sabun_cnt0;
    s16 Timer0;
    s16 Timer3;
    u32 *pSa_dat_head;
    s16 Size_x;
    s16 Size_y;
    s16 Size_z;
    u8 pad92[2];
    u8 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
} MODEL_WORK;

typedef struct {
    u32 Be_flg;
    u8 pad04[0x14 - 0x04];
    u32 *pTmd;
    u8 pad18[0x24 - 0x18];
    s16 M[3][3];
    u8 pad36[0x80 - 0x36];
    u32 *pSuper;
    u8 pad84[0x107 - 0x84];
    u8 Parts_num;
    u8 pad108[0x11C - 0x108];
    MATRIX Super_matrix;
    s16 Super_vector[4];
    u8 pad144[0x198 - 0x144];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u16 dummy00;
    u16 Bone_ofs;
    u16 Parts_cnt;
    u16 Rec_hi;
} KAN_HEAD;

extern MATRIX gIdentityMatrix;

u32 *buildModelGt3Primitives(MODEL_WORK *pMw, u32 *pPacket, u32 Flg);
u32 *PresetObjectGT4_neo(MODEL_WORK *pMw, u32 *pPacket, u32 Flg);

/**
 * Links a skeleton (KAN) definition to enemy parts work entries.
 * Initializes each part's transform/state, builds TMD/packet pointers, copies bone positions,
 * and connects child parts to their parent part or root matrix. Returns the updated packet pointer.
 */
u32 linkPartsWork(ENEMY_WORK *pEm, u32 Packet_top, u16 *pKan, u32 Flg) {
    volatile s32 Rsv[30];
    u32 link_cnt;
    u32 part_no;
    PARTS_W *pTop;
    PARTS_W *pCur;
    u8 *pLinkBase;
    u8 *pChild;
    TMD_MEM *pTmd_cur;
    u32 *pG_packet;
    u32 parts_num;
    u32 cnt;
    u32 *pLink;
    s16 *pPos;

    part_no = 0;
    pPos = &((s16 *)pKan)[4];
    parts_num = pEm->Parts_num;
    pCur = pEm->pSin_parts_ptr;
    pTmd_cur = (TMD_MEM *)pEm->pTmd;
    link_cnt = ((KAN_HEAD *)pKan)->Parts_cnt;
    pLinkBase = (u8 *)pKan + (pKan[0] & 0xFFFC);
    pLink = (u32 *)pLinkBase;

    pCur->pSuper = (u32 *)pEm->M;
    pCur->pOya_parts = (u8 *)&pEm->Be_flg;
    *(u32 *)&pEm->Super_vector[0] = 0;
    pEm->Super_vector[2] = 0;
    pEm->Super_matrix = gIdentityMatrix;
    pEm->pSuper = (u32 *)&pEm->Super_matrix;

    pTop = pCur;
    while (parts_num-- > 0) {
        pCur->Poly_rgb = 0x808080;

        *(u32 *)&pCur->Workm.m[0][0] = 0x1000;
        *(u32 *)&pCur->Workm.m[0][2] = 0;
        *(u32 *)&pCur->Workm.m[1][1] = 0x1000;
        *(u32 *)&pCur->Workm.m[2][0] = 0;
        *(u32 *)&pCur->Workm.m[2][2] = 0x1000;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;

        *(u32 *)&pCur->M[0][0] = 0x1000;
        *(u32 *)&pCur->M[0][2] = 0;
        *(u32 *)&pCur->M[1][1] = 0x1000;
        *(u32 *)&pCur->M[2][0] = 0;
        *(u32 *)&pCur->M[2][2] = 0x1000;

        pCur->Attribute = 0;
        *(u32 *)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;

        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;

        pCur->Be_flg = 1;
        *(s16 *)&pCur->Workm.t[0] = 0;
        pCur->Parts_no = part_no;

        pCur->pTmd = (u32 *)pTmd_cur;
        pCur->pTmd2 = (u32 *)(pTmd_cur + 1);

        pG_packet = buildModelGt3Primitives((MODEL_WORK *)&pCur->Attribute, (u32 *)Packet_top, Flg);
        Packet_top = (u32)PresetObjectGT4_neo((MODEL_WORK *)&pCur->Attribute, pG_packet, Flg);

        pCur->Pos_x = (s32)pPos[0];
        pCur->Old_x = (s16)pCur->Pos_x;
        pCur->Pos_y = (s32)pPos[1];
        pCur->Old_y = (s16)pCur->Pos_y;
        pCur->Pos_z = (s32)pPos[2];
        pCur->Old_z = (s16)pCur->Pos_z;
        pPos += 3;

        if (link_cnt != 0) {
            pChild = pLinkBase + (*pLink >> 16);
            cnt = *pLink & 0xFFFF;
            while (cnt-- > 0) {
                pTop[*pChild].pSuper = (u32 *)&pCur->Workm;
                pTop[*pChild].pOya_parts = (u8 *)&pCur->Be_flg;
                pChild++;
            }
            pLink++;
            link_cnt--;
        } else {
            pCur->pSuper = (u32 *)&gIdentityMatrix;
            pCur->pOya_parts = NULL;
        }

        pCur++;
        pTmd_cur += 2;
        part_no++;
    }
    return Packet_top;
}
