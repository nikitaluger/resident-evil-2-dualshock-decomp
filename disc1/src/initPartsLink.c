typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    u32 be; u32 attr; u32 *pTmd; u32 *pPck; u32 *pTmd2; u32 *pPck2;
    s16 M[3][3]; u8 p1[2]; s32 Px; s32 Py; s32 Pz;
    s16 Ox; s16 Oy; s16 Oz; u8 p2[0x48 - 0x3E];
    MATRIX W; s16 Cx; s16 Cy; s16 Cz; u8 p3[2];
    u32 rgb; u32 *pSup; u8 no; u8 p5[0x94 - 0x79];
    u8 *pOya; s16 Free[10];
} PARTS_W;
typedef struct {
    u32 be; u8 p0[0x24 - 4]; s16 M[3][3]; u8 p1[0x80 - 0x36];
    u32 *pSup; u8 p2[0x107 - 0x84]; u8 Pnum; u8 p3[0x11C - 0x108];
    MATRIX Sm; s16 Sv[4]; u8 p4[0x198 - 0x144]; PARTS_W *pParts;
} EW;
typedef struct { u16 d0; u16 Bone; u16 Pcnt; u16 Rec; } KAN;
extern MATRIX gIdentityMatrix;

/**
 * Packet-less sibling of linkPartsWork: walks the enemy's parts and the KAN skeleton record, resets
 * each part's matrices to identity, copies its bone position and links each child part to its parent's
 * work matrix (root parts point at gIdentityMatrix). No TMD or packet setup, so it only prepares the
 * transform hierarchy.
 */
void initPartsLink(EW *pEm, u16 *pKan) {
    volatile s32 Rsv[30];
    u32 link_cnt, part_no, n, cnt;
    PARTS_W *pTop, *pCur;
    u8 *pLinkBase, *pChild;
    u32 *pLink;
    s16 *pPos;

    part_no = 0;
    pPos = &((s16 *)pKan)[4];
    n = pEm->Pnum;
    pCur = pEm->pParts;
    pTop = pCur;
    link_cnt = ((KAN *)pKan)->Pcnt;
    pLinkBase = (u8 *)pKan + (pKan[0] & 0xFFFC);
    pLink = (u32 *)pLinkBase;

    pCur->pSup = (u32 *)pEm->M;
    pCur->pOya = (u8 *)&pEm->be;
    *(u32 *)&pEm->Sv[0] = 0;
    pEm->Sv[2] = 0;
    pEm->Sm = gIdentityMatrix;
    pEm->pSup = (u32 *)&pEm->Sm;

    while (n-- > 0) {
        pCur->rgb = 0x808080;
        *(u32 *)&pCur->W.m[0][0] = 0x1000;
        *(u32 *)&pCur->W.m[0][2] = 0;
        *(u32 *)&pCur->W.m[1][1] = 0x1000;
        *(u32 *)&pCur->W.m[2][0] = 0;
        *(u32 *)&pCur->W.m[2][2] = 0x1000;
        pCur->W.t[0] = 0;
        pCur->W.t[1] = 0;
        pCur->W.t[2] = 0;
        *(u32 *)&pCur->M[0][0] = 0x1000;
        *(u32 *)&pCur->M[0][2] = 0;
        *(u32 *)&pCur->M[1][1] = 0x1000;
        *(u32 *)&pCur->M[2][0] = 0;
        *(u32 *)&pCur->M[2][2] = 0x1000;
        pCur->attr = 0;
        *(u32 *)&pCur->Cx = 0;
        pCur->Cz = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;
        pCur->be = 1;
        *(s16 *)&pCur->W.t[0] = 0;
        pCur->no = part_no;
        pCur->Px = (s32)pPos[0];
        pCur->Ox = (s16)pCur->Px;
        pCur->Py = (s32)pPos[1];
        pCur->Oy = (s16)pCur->Py;
        pCur->Pz = (s32)pPos[2];
        pCur->Oz = (s16)pCur->Pz;
        pPos += 3;
        if (link_cnt != 0) {
            pChild = pLinkBase + (*pLink >> 16);
            cnt = *pLink & 0xFFFF;
            while (cnt-- > 0) {
                pTop[*pChild].pSup = (u32 *)&pCur->W;
                pTop[*pChild].pOya = (u8 *)&pCur->be;
                pChild++;
            }
            pLink++;
            link_cnt--;
        } else {
            pCur->pSup = (u32 *)&gIdentityMatrix;
            pCur->pOya = NULL;
        }
        pCur++;
        part_no++;
    }
}
